// Strict input encoding normalization for the attribute-only XML readers.
// No XML grammar, filesystem access, or game dependencies.
#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace nfh84::xml_text {

struct Error : std::runtime_error { using std::runtime_error::runtime_error; };
enum class Encoding { utf8, utf8Bom, utf16LE, utf16BE, latin1 };

struct Text {
    std::string converted;             // owned UTF-8 for UTF-16 input
    std::string_view originalWithoutBom;  // borrowed for UTF-8 input: caller retains it
    Encoding encoding = Encoding::utf8;
    bool ascii = false;

    std::string_view view() const noexcept {
        if (encoding != Encoding::utf8 && encoding != Encoding::utf8Bom) return converted;
        return originalWithoutBom;
    }

    bool agreesWithDeclaration(std::string_view declared) const {
        auto matched = [&](std::string_view expected) {
            if (declared.size() != expected.size()) return false;
            for (std::size_t i = 0; i < declared.size(); ++i) {
                char c = declared[i];
                if (c >= 'A' && c <= 'Z') c = char(c - 'A' + 'a');
                if (c != expected[i]) return false;
            }
            return true;
        };
        if (encoding == Encoding::utf16LE) return matched("utf-16") || matched("utf-16le");
        if (encoding == Encoding::utf16BE) return matched("utf-16") || matched("utf-16be");
        return matched("utf-8") || (encoding == Encoding::utf8 && ascii && matched("us-ascii"));
    }
};

inline bool xmlCharacter(std::uint32_t c) noexcept {
    return (c >= 0x20 && c <= 0xd7ff) || (c >= 0xe000 && c <= 0xfffd) ||
           (c >= 0x10000 && c <= 0x10ffff) || c == 9 || c == 10 || c == 13;
}
namespace detail {
inline void appendValidCodePoint(std::string& out, std::uint32_t c) {
    if (c <= 0x7f) out.push_back(static_cast<char>(c));
    else if (c <= 0x7ff) {
        out.push_back(static_cast<char>(0xc0 | (c >> 6)));
        out.push_back(static_cast<char>(0x80 | (c & 63)));
    } else if (c <= 0xffff) {
        out.push_back(static_cast<char>(0xe0 | (c >> 12)));
        out.push_back(static_cast<char>(0x80 | ((c >> 6) & 63)));
        out.push_back(static_cast<char>(0x80 | (c & 63)));
    } else {
        out.push_back(static_cast<char>(0xf0 | (c >> 18)));
        out.push_back(static_cast<char>(0x80 | ((c >> 12) & 63)));
        out.push_back(static_cast<char>(0x80 | ((c >> 6) & 63)));
        out.push_back(static_cast<char>(0x80 | (c & 63)));
    }
}

[[noreturn]] inline void encodingError(const char* why, std::size_t offset) {
    throw Error(std::string(why) + " at source byte " + std::to_string(offset));
}

inline std::string decodeUtf16(std::string_view input, Encoding encoding) {
    // Includes the leading BOM; source-byte diagnostics include it too.
    if (input.size() % 2) encodingError("Truncated UTF-16 code unit", input.size() - 1);
    const auto unitAt = [=](std::size_t i) -> std::uint32_t {
        const auto first = static_cast<unsigned char>(input[i]);
        const auto second = static_cast<unsigned char>(input[i + 1]);
        return encoding == Encoding::utf16LE ? (second << 8) | first : (first << 8) | second;
    };
    std::string out;
    out.reserve(input.size() - 2);
    for (std::size_t i = 2; i < input.size(); i += 2) {
        const auto start = i;
        auto code = unitAt(i);
        if (code >= 0xd800 && code <= 0xdbff) {
            if (i + 2 == input.size()) encodingError("Missing UTF-16 low surrogate", i);
            const auto low = unitAt(i + 2);
            if (low < 0xdc00 || low > 0xdfff) encodingError("Invalid UTF-16 low surrogate", i + 2);
            code = 0x10000 + ((code - 0xd800) << 10) + (low - 0xdc00);
            i += 2;
        } else if (code >= 0xdc00 && code <= 0xdfff) encodingError("Unpaired UTF-16 low surrogate", i);
        if (!xmlCharacter(code)) encodingError("Invalid XML character", start);
        appendValidCodePoint(out, code);
    }
    return out;
}

inline bool validUtf8IsAscii(std::string_view input, std::size_t bomBytes) {
    bool ascii = true;
    for (auto i = bomBytes; i < input.size();) {
        const auto c = static_cast<unsigned char>(input[i]);
        const auto start = i++;
        std::uint32_t code = c, minCode = 0;
        unsigned count = 0;
        if (c >= 0x80) {
            ascii = false;
            if (c >= 0xc2 && c <= 0xdf) { count = 1; code = c & 0x1f; minCode = 0x80; }
            else if (c >= 0xe0 && c <= 0xef) { count = 2; code = c & 0xf; minCode = 0x800; }
            else if (c >= 0xf0 && c <= 0xf4) { count = 3; code = c & 7; minCode = 0x10000; }
            else encodingError("Invalid UTF-8 lead byte", start);
            if (count > input.size() - i) encodingError("Truncated UTF-8 sequence", start);
            while (count) {
                --count;
                const auto next = static_cast<unsigned char>(input[i]);
                if ((next & 0xc0) != 0x80) encodingError("Invalid UTF-8 continuation", i);
                code = (code << 6) | (next & 0x3f);
                ++i;
            }
            if (code < minCode) encodingError("Overlong UTF-8 sequence", start);
        }
        // Also rejects surrogates, non-XML control codes and values > U+10FFFF.
        if (!xmlCharacter(code)) encodingError("Invalid XML character", start);
    }
    return ascii;
}

} // namespace detail

inline void appendCodePoint(std::string& out, std::uint32_t c) {
    if (!xmlCharacter(c)) throw Error("Invalid XML character reference");
    detail::appendValidCodePoint(out, c);
}

inline Text decode(std::string_view input, std::size_t byteLimit = 2 * 1024 * 1024) {
    if (input.size() > byteLimit) detail::encodingError("XML byte limit", 0);
    // FF FE 00 00 denotes UTF-32LE, not UTF-16LE XML.
    if (input.substr(0, 4) == std::string_view("\xff\xfe\0\0", 4) ||
        input.substr(0, 4) == std::string_view("\0\0\xfe\xff", 4))
        detail::encodingError("UTF-32 XML not supported", 0);
    Text result;
    if (input.substr(0, 2) == "\xff\xfe") result.encoding = Encoding::utf16LE;
    else if (input.substr(0, 2) == "\xfe\xff") result.encoding = Encoding::utf16BE;
    if (result.encoding == Encoding::utf16LE || result.encoding == Encoding::utf16BE) {
        result.converted = detail::decodeUtf16(input, result.encoding);
    } else {
        const std::size_t bomBytes = input.substr(0, 3) == "\xef\xbb\xbf" ? 3 : 0;
        if (bomBytes) result.encoding = Encoding::utf8Bom;
        result.ascii = detail::validUtf8IsAscii(input, bomBytes);
        result.originalWithoutBom = input.substr(bomBytes);
    }
    if (result.view().size() > byteLimit) detail::encodingError("Decoded XML byte limit", 0);
    return result;
}

// Level files are often saved without a declaration in a single-byte code page
// (Peep, Sofa and Mail themselves carry 0xB4 in comments). Such a file is not
// UTF-8: every byte is one character, as in the shipped files. A file that
// names its encoding or has a BOM is held to it.
inline Text decodeLegacy(std::string_view input, std::size_t byteLimit = 2 * 1024 * 1024) {
    try { return decode(input, byteLimit); }
    catch (const Error&) {
        const auto first = static_cast<unsigned char>(input.empty() ? 0 : input.front());
        const auto header = input.substr(0, input.find('>'));
        if (input.size() > byteLimit || first >= 0xef || !first ||
            (header.substr(0, 5) == "<?xml" && header.find("encoding") != std::string_view::npos)) throw;
        std::string widened;
        widened.reserve(input.size() + 64);
        for (std::size_t i = 0; i < input.size(); ++i) {
            const auto c = static_cast<unsigned char>(input[i]);
            if (!xmlCharacter(c)) detail::encodingError("Invalid XML character", i);
            detail::appendValidCodePoint(widened, c);
        }
        Text result;
        result.converted = std::move(widened);
        result.encoding = Encoding::latin1;
        return result;
    }
}

// game.exe 0x4205b0 and its copy in Loader.dll hand text between tags to a
// callback nobody uses, and 0x420bb0 ends a comment only at "-->". Returns the
// offset of the next tag, or the end of the text.
inline std::size_t nextTag(std::string_view text, std::size_t at) {
    while (at < text.size()) {
        if (text[at] != '<') { ++at; continue; }
        if (text.substr(at, 4) != "<!--") return at;
        const auto end = text.find("-->", at + 4);
        if (end == std::string_view::npos) throw Error("Unterminated XML comment");
        at = end + 3;
    }
    return text.size();
}

} // namespace nfh84::xml_text
