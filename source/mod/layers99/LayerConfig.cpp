#define NOMINMAX
#include "LayerConfig.h"

#include <Windows.h>
#include <XmlLite.h>
#include <wrl/client.h>

#include <charconv>
#include <cmath>
#include <cstring>
#include <string_view>
#include <system_error>

#pragma comment(lib, "xmllite.lib")
#pragma comment(lib, "ole32.lib")

namespace LayerConfig {
namespace {

using Microsoft::WRL::ComPtr;

constexpr DWORD maxConfigBytes = 64u * 1024u;

void defaults(Settings& settings) noexcept {
    for (auto& setting : settings) {
        setting = {LayerBlend::Mode::Normal, 1.0f};
    }
}

bool equals(std::wstring_view value, const wchar_t* expected) noexcept {
    return value == expected;
}

bool whitespace(std::wstring_view value) noexcept {
    for (const wchar_t ch : value) {
        if (ch != L' ' && ch != L'\t' && ch != L'\r' && ch != L'\n') {
            return false;
        }
    }
    return true;
}

std::string hresultText(HRESULT result) {
    return std::to_string(static_cast<unsigned long>(result));
}

bool fail(std::string& error, const char* message) {
    error = message;
    return false;
}

bool readFile(const wchar_t* path, std::string& bytes, bool& missing,
              std::string& error) {
    missing = false;
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        const DWORD code = GetLastError();
        if (code == ERROR_FILE_NOT_FOUND || code == ERROR_PATH_NOT_FOUND) {
            missing = true;
            return true;
        }
        error = "cannot open config file (Windows error " + std::to_string(code) + ")";
        return false;
    }

    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size)) {
        const DWORD code = GetLastError();
        CloseHandle(file);
        error = "cannot read config file size (Windows error " + std::to_string(code) + ")";
        return false;
    }
    if (size.QuadPart < 0 || size.QuadPart > maxConfigBytes) {
        CloseHandle(file);
        return fail(error, "config file exceeds the 64 KiB limit");
    }

    bytes.resize(static_cast<std::size_t>(size.QuadPart));
    DWORD bytesRead = 0;
    const DWORD requested = static_cast<DWORD>(bytes.size());
    const BOOL readOk = requested == 0 || ReadFile(file, bytes.data(), requested, &bytesRead, nullptr);
    if (!readOk || bytesRead != requested) {
        const DWORD code = readOk ? ERROR_HANDLE_EOF : GetLastError();
        CloseHandle(file);
        error = "cannot read complete config file (Windows error " + std::to_string(code) + ")";
        return false;
    }

    char extra = 0;
    DWORD extraRead = 0;
    const BOOL extraOk = ReadFile(file, &extra, 1, &extraRead, nullptr);
    CloseHandle(file);
    if (!extraOk) {
        const DWORD code = GetLastError();
        error = "cannot finish reading config file (Windows error " + std::to_string(code) + ")";
        return false;
    }
    if (extraRead != 0) {
        return fail(error, "config file exceeds the 64 KiB limit");
    }
    return true;
}

bool ascii(std::wstring_view input, std::string& output) {
    output.clear();
    output.reserve(input.size());
    for (const wchar_t ch : input) {
        if (ch > 0x7f) return false;
        output.push_back(static_cast<char>(ch));
    }
    return true;
}

bool parseId(std::wstring_view text, std::size_t& id) noexcept {
    if (text.empty()) return false;
    unsigned int value = 0;
    for (const wchar_t ch : text) {
        if (ch < L'0' || ch > L'9') return false;
        value = value * 10u + static_cast<unsigned int>(ch - L'0');
        if (value >= 100u) return false;
    }
    id = static_cast<std::size_t>(value);
    return true;
}

bool parseOpacity(std::wstring_view text, float& opacity) {
    std::string value;
    if (!ascii(text, value) || value.empty()) return false;

    const char* begin = value.data();
    const char* const end = begin + value.size();
    if (*begin == '+') ++begin;
    if (begin == end) return false;

    float parsed = 0.0f;
    const auto result = std::from_chars(begin, end, parsed, std::chars_format::general);
    if (result.ec != std::errc{} || result.ptr != end || !std::isfinite(parsed) ||
        parsed < 0.0f || parsed > 1.0f) {
        return false;
    }
    opacity = parsed;
    return true;
}

bool getName(IXmlReader* reader, std::wstring_view& name) noexcept {
    const wchar_t* localName = nullptr;
    UINT localLength = 0;
    const wchar_t* namespaceUri = nullptr;
    UINT namespaceLength = 0;
    if (FAILED(reader->GetLocalName(&localName, &localLength)) ||
        FAILED(reader->GetNamespaceUri(&namespaceUri, &namespaceLength)) ||
        namespaceLength != 0) {
        return false;
    }
    name = std::wstring_view(localName, localLength);
    return true;
}

bool parseLayerAttributes(IXmlReader* reader, Settings& settings,
                          std::array<bool, 100>& assigned, std::string& error) {
    bool hasId = false;
    std::size_t id = 0;
    LayerBlend::Mode mode = LayerBlend::Mode::Normal;
    float opacity = 1.0f;
    HRESULT hr = reader->MoveToFirstAttribute();
    while (hr == S_OK) {
        std::wstring_view name;
        if (!getName(reader, name)) {
            return fail(error, "namespaced attributes are not supported");
        }
        const wchar_t* valuePtr = nullptr;
        UINT valueLength = 0;
        if (FAILED(reader->GetValue(&valuePtr, &valueLength))) {
            return fail(error, "cannot read layer attribute");
        }
        const std::wstring_view value(valuePtr, valueLength);
        if (equals(name, L"id")) {
            if (hasId) return fail(error, "duplicate id attribute");
            hasId = true;
            if (!parseId(value, id)) return fail(error, "layer id must be an integer from 0 to 99");
        } else if (equals(name, L"mode")) {
            std::string asciiMode;
            if (!ascii(value, asciiMode) || !LayerBlend::parse(asciiMode, mode)) {
                return fail(error, "layer mode is unknown");
            }
        } else if (equals(name, L"opacity")) {
            if (!parseOpacity(value, opacity)) {
                return fail(error, "layer opacity must be a finite number from 0 to 1");
            }
        } else {
            return fail(error, "unknown layer attribute");
        }
        hr = reader->MoveToNextAttribute();
    }
    if (FAILED(hr)) return fail(error, "cannot read layer attributes");
    if (FAILED(reader->MoveToElement())) return fail(error, "cannot return to layer element");
    if (!hasId) return fail(error, "layer is missing its id attribute");
    if (assigned[id]) return fail(error, "duplicate layer id");
    assigned[id] = true;
    settings[id] = {mode, opacity};
    return true;
}

bool parseXml(const std::string& bytes, Settings& parsed, std::string& error) {
    ComPtr<IStream> stream;
    HRESULT hr = CreateStreamOnHGlobal(nullptr, TRUE, stream.GetAddressOf());
    if (FAILED(hr)) {
        error = "cannot create XML input stream (HRESULT " + hresultText(hr) + ")";
        return false;
    }
    ULONG written = 0;
    hr = stream->Write(bytes.data(), static_cast<ULONG>(bytes.size()), &written);
    if (FAILED(hr) || written != bytes.size()) {
        error = "cannot buffer XML input";
        return false;
    }
    LARGE_INTEGER zero{};
    hr = stream->Seek(zero, STREAM_SEEK_SET, nullptr);
    if (FAILED(hr)) {
        error = "cannot rewind XML input stream";
        return false;
    }

    ComPtr<IXmlReader> reader;
    hr = CreateXmlReader(__uuidof(IXmlReader), reinterpret_cast<void**>(reader.GetAddressOf()), nullptr);
    if (FAILED(hr)) {
        error = "cannot create XML reader (HRESULT " + hresultText(hr) + ")";
        return false;
    }
    hr = reader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit);
    if (SUCCEEDED(hr)) hr = reader->SetProperty(XmlReaderProperty_XmlResolver, 0);
    if (SUCCEEDED(hr)) hr = reader->SetInput(stream.Get());
    if (FAILED(hr)) {
        error = "cannot configure secure XML reader (HRESULT " + hresultText(hr) + ")";
        return false;
    }

    bool rootSeen = false;
    bool rootClosed = false;
    bool layerOpen = false;
    std::array<bool, 100> assigned{};
    XmlNodeType type = XmlNodeType_None;
    while ((hr = reader->Read(&type)) == S_OK) {
        UINT depth = 0;
        if (FAILED(reader->GetDepth(&depth))) return fail(error, "cannot determine XML depth");

        if (type == XmlNodeType_Element) {
            std::wstring_view name;
            if (!getName(reader.Get(), name)) return fail(error, "namespaced elements are not supported");
            const BOOL empty = reader->IsEmptyElement();
            if (depth == 0) {
                if (rootSeen || !equals(name, L"layers")) {
                    return fail(error, "root element must be <layers>");
                }
                rootSeen = true;
                if (FAILED(reader->MoveToFirstAttribute())) return fail(error, "cannot inspect root attributes");
                if (reader->GetNodeType(&type) == S_OK && type == XmlNodeType_Attribute) {
                    return fail(error, "<layers> does not accept attributes");
                }
                if (FAILED(reader->MoveToElement())) return fail(error, "cannot return to root element");
                rootClosed = empty != FALSE;
            } else if (depth == 1 && rootSeen && !rootClosed) {
                if (!equals(name, L"layer")) return fail(error, "only <layer> elements are allowed inside <layers>");
                if (layerOpen) return fail(error, "nested layer elements are not allowed");
                if (!parseLayerAttributes(reader.Get(), parsed, assigned, error)) return false;
                layerOpen = empty == FALSE;
            } else {
                return fail(error, "unexpected nested XML element");
            }
        } else if (type == XmlNodeType_EndElement) {
            std::wstring_view name;
            if (!getName(reader.Get(), name)) return fail(error, "namespaced closing elements are not supported");
            if (equals(name, L"layer") && layerOpen) {
                layerOpen = false;
            } else if (equals(name, L"layers") && rootSeen && !rootClosed && !layerOpen) {
                rootClosed = true;
            } else {
                return fail(error, "unexpected XML closing element");
            }
        } else if (type == XmlNodeType_Text || type == XmlNodeType_CDATA) {
            const wchar_t* value = nullptr;
            UINT length = 0;
            if (FAILED(reader->GetValue(&value, &length)) ||
                layerOpen || !whitespace(std::wstring_view(value, length))) {
                return fail(error, "text content is not allowed");
            }
        } else if (type == XmlNodeType_Whitespace && layerOpen) {
            return fail(error, "layer elements do not accept text content");
        } else if (type == XmlNodeType_DocumentType) {
            return fail(error, "DOCTYPE declarations are prohibited");
        }
    }
    if (FAILED(hr)) {
        UINT line = 0;
        UINT column = 0;
        reader->GetLineNumber(&line);
        reader->GetLinePosition(&column);
        error = "invalid XML at line " + std::to_string(line) + ", column " +
                std::to_string(column) + " (HRESULT " + hresultText(hr) + ")";
        return false;
    }
    if (!rootSeen || !rootClosed || layerOpen) return fail(error, "incomplete <layers> document");
    return true;
}

} // namespace

bool load(const wchar_t* path, Settings& settings, std::string& error) {
    defaults(settings);
    error.clear();
    if (path == nullptr || *path == L'\0') return fail(error, "config path is empty");

    std::string bytes;
    bool missing = false;
    if (!readFile(path, bytes, missing, error)) return false;
    if (missing) return true;

    Settings parsed;
    defaults(parsed);
    if (!parseXml(bytes, parsed, error)) {
        defaults(settings);
        return false;
    }
    settings = parsed;
    return true;
}

} // namespace LayerConfig
