#include "LayerConfig.h"

#include <Windows.h>

#include <cmath>
#include <cstdio>
#include <string>
#include <string_view>

namespace {

int failures = 0;

void check(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", message);
        ++failures;
    }
}

bool writeFile(const std::wstring& path, std::string_view contents) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    const BOOL ok = WriteFile(file, contents.data(), static_cast<DWORD>(contents.size()),
                              &written, nullptr);
    CloseHandle(file);
    return ok != FALSE && written == contents.size();
}

bool allDefaults(const LayerConfig::Settings& settings) {
    for (const auto& setting : settings) {
        if (setting.mode != LayerBlend::Mode::Normal || setting.opacity != 1.0f) return false;
    }
    return true;
}

void checkFailureDefaults(const std::wstring& path, std::string_view xml,
                          const char* testName) {
    check(writeFile(path, xml), "write test config");
    LayerConfig::Settings settings{};
    std::string error;
    const bool loaded = LayerConfig::load(path.c_str(), settings, error);
    check(!loaded, testName);
    check(!error.empty(), "invalid config returns a useful error");
    check(allDefaults(settings), "invalid config resets all layers to defaults");
}

} // namespace

int main() {
    wchar_t temp[MAX_PATH]{};
    check(GetTempPathW(MAX_PATH, temp) != 0, "get temporary directory");
    std::wstring directory(temp);
    directory += L"Layers99_Config_";
    directory += std::to_wstring(GetCurrentProcessId());
    check(CreateDirectoryW(directory.c_str(), nullptr) != FALSE, "create test directory");
    const std::wstring path = directory + L"\\配置.xml";
    const std::wstring missingPath = directory + L"\\missing-ö.xml";

    LayerConfig::Settings settings{};
    std::string error;
    check(LayerConfig::load(missingPath.c_str(), settings, error), "missing optional file succeeds");
    check(error.empty() && allDefaults(settings), "missing file uses normal/opacity-one defaults");

    const std::string valid =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
        "<!-- 配置 -->\n"
        "<layers><layer id=\"10\" mode=\"multiply\" opacity=\"0.6\"/>"
        "<layer id=\"99\" mode=\"luminosity\" opacity=\"0\"/>"
        "<layer id=\"0\" opacity=\"1\"/></layers>";
    check(writeFile(path, valid), "write valid Unicode-path config");
    const bool validLoaded = LayerConfig::load(path.c_str(), settings, error);
    check(validLoaded, validLoaded ? "valid config loads" : error.c_str());
    check(error.empty(), "valid config clears error");
    check(settings[10].mode == LayerBlend::Mode::Multiply &&
          std::fabs(settings[10].opacity - 0.6f) < 0.0001f,
          "known mode and fractional opacity load");
    check(settings[99].mode == LayerBlend::Mode::Luminosity && settings[99].opacity == 0.0f,
          "id 99 and lower opacity boundary load");
    check(settings[0].mode == LayerBlend::Mode::Normal && settings[0].opacity == 1.0f,
          "id 0 and upper opacity boundary load");
    check(settings[1].mode == LayerBlend::Mode::Normal && settings[1].opacity == 1.0f,
          "unmentioned layers keep defaults");

    std::string allModes = "<layers>";
    for (std::size_t i = 0; i < LayerBlend::names.size(); ++i) {
        allModes += "<layer id=\"" + std::to_string(i) + "\" mode=\"";
        allModes.append(LayerBlend::names[i]);
        allModes += "\"/>";
    }
    allModes += "</layers>";
    check(writeFile(path, allModes), "write all-modes config");
    check(LayerConfig::load(path.c_str(), settings, error), "all 27 blend modes load");
    bool everyModeLoaded = true;
    for (std::size_t i = 0; i < LayerBlend::names.size(); ++i) {
        everyModeLoaded = everyModeLoaded && settings[i].mode == static_cast<LayerBlend::Mode>(i);
    }
    check(everyModeLoaded, "all mode names map to their definitions");

    check(writeFile(path, "<layers><layer id=\"3\"/></layers>"), "write default-attribute config");
    const bool defaultsLoaded = LayerConfig::load(path.c_str(), settings, error);
    check(defaultsLoaded, defaultsLoaded ? "omitted attributes load" : error.c_str());
    check(settings[3].mode == LayerBlend::Mode::Normal && settings[3].opacity == 1.0f,
          "omitted mode and opacity use defaults");

    checkFailureDefaults(path, "<layers><layer id=\"2\"/><layer id=\"2\"/></layers>",
                         "duplicate layer ids are rejected");
    checkFailureDefaults(path, "<layers><layer id=\"2\" mode=\"mystery\"/></layers>",
                         "unknown blend mode is rejected");
    checkFailureDefaults(path, "<layers><layer id=\"2\" extra=\"x\"/></layers>",
                         "unknown layer attributes are rejected");
    checkFailureDefaults(path, "<layers unexpected=\"x\"/>", "unknown root attributes are rejected");
    checkFailureDefaults(path, "<layers><other id=\"2\"/></layers>", "unknown elements are rejected");
    checkFailureDefaults(path, "<layers><layer id=\"100\"/></layers>", "out-of-range ids are rejected");
    checkFailureDefaults(path, "<layers><layer id=\"2\"> </layer></layers>",
                         "layer elements do not accept text content");
    checkFailureDefaults(path, "<layers><layer id=\"2\" opacity=\"-0.01\"/></layers>",
                         "opacity below zero is rejected, not clamped");
    checkFailureDefaults(path, "<layers><layer id=\"2\" opacity=\"1.01\"/></layers>",
                         "opacity above one is rejected, not clamped");
    checkFailureDefaults(path, "<layers><layer id=\"2\" opacity=\"NaN\"/></layers>",
                         "non-finite opacity is rejected");
    checkFailureDefaults(path, "<layers><layer id=\"2\"/><broken></layers>",
                         "malformed XML is rejected atomically");
    checkFailureDefaults(path,
        "<!DOCTYPE layers [<!ENTITY xxe SYSTEM \"file:///C:/Windows/win.ini\">]>"
        "<layers><layer id=\"2\" mode=\"&xxe;\"/></layers>",
        "DOCTYPE and external entities are prohibited");

    std::string atLimit = "<layers/>";
    atLimit.append(64u * 1024u - atLimit.size(), ' ');
    check(writeFile(path, atLimit), "write config at byte limit");
    check(LayerConfig::load(path.c_str(), settings, error), "config exactly 64 KiB loads");
    check(allDefaults(settings), "empty config at byte limit retains defaults");

    const std::string oversized(64u * 1024u + 1u, ' ');
    checkFailureDefaults(path, oversized, "config larger than 64 KiB is rejected");

    DeleteFileW(path.c_str());
    RemoveDirectoryW(directory.c_str());
    if (failures != 0) {
        std::fprintf(stderr, "%d test(s) failed\n", failures);
        return 1;
    }
    std::puts("LayerConfig tests passed");
    return 0;
}
