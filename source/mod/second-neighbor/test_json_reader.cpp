#include "JsonReader.h"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

int checks = 0;

bool expect(bool condition, const char* label) {
    ++checks;
    if (!condition) std::cerr << "FAIL: " << label << '\n';
    return condition;
}

bool parses(const std::string& source, NeighborJson::Value* result = nullptr) {
    NeighborJson::Value value;
    std::string error;
    const bool ok = NeighborJson::parse(source, value, error);
    if (!ok) std::cerr << "Unexpected parse failure: " << error << '\n';
    if (ok && result) *result = std::move(value);
    return ok;
}

bool rejects(const std::string& source, const char* label) {
    NeighborJson::Value value;
    value.type = NeighborJson::Type::String;
    value.text = "keep";
    std::string error;
    const bool rejected = !NeighborJson::parse(source, value, error);
    return expect(rejected, label) &&
           expect(value.type == NeighborJson::Type::String && value.text == "keep",
                  "failed parse leaves output unchanged") &&
           expect(error.find("line ") != std::string::npos &&
                  error.find("column ") != std::string::npos,
                  "failure has line and column");
}

bool testValuesAndUnicode() {
    NeighborJson::Value value;
    bool ok = expect(parses("\xef\xbb\xbf{\"name\":\"Woody\",\"n\":-1.25e+3,\"yes\":true,\"no\":false,\"none\":null,\"a\":[1,{}]}", &value),
                      "BOM and nested object parse");
    ok &= expect(value.type == NeighborJson::Type::Object && value.object.size() == 6,
                 "object type and members");
    ok &= expect(value.object["n"].type == NeighborJson::Type::Number &&
                 value.object["n"].text == "-1.25e+3", "number lexeme retained");
    ok &= expect(value.object["yes"].type == NeighborJson::Type::Bool &&
                 value.object["yes"].text == "true", "true literal stored");
    ok &= expect(value.object["none"].type == NeighborJson::Type::Null,
                 "null literal stored");

    const std::string emoji = "\xf0\x9f\x98\x80";
    ok &= expect(parses("\"\\uD83D\\uDE00\"", &value) && value.text == emoji,
                 "surrogate pair decodes to UTF-8");
    ok &= expect(parses("\"\xd0\x92\xd1\x83\xd0\xb4\xd0\xb8\"", &value) &&
                 value.text == "\xd0\x92\xd1\x83\xd0\xb4\xd0\xb8",
                 "raw UTF-8 string preserved");

    return ok;
}

bool testNumbers() {
    const char* valid[] = {"0", "-0", "9", "-12", "1.0", "0.25", "1e0", "-1E+9", "2e-3"};
    bool ok = true;
    for (const char* item : valid) {
        NeighborJson::Value value;
        ok &= expect(parses(item, &value) && value.type == NeighborJson::Type::Number &&
                     value.text == item, "valid JSON number");
    }

    const char* invalid[] = {"01", "-01", "+1", ".1", "1.", "-", "1e", "1e+", "1e-", "--1", "NaN", "Infinity"};
    for (const char* item : invalid) ok &= rejects(item, "invalid number rejected");
    return ok;
}

bool testMalformedJson() {
    bool ok = true;
    ok &= rejects("", "empty input rejected");
    ok &= rejects("null x", "trailing junk rejected");
    ok &= rejects("[1,]", "trailing array comma rejected");
    ok &= rejects("{\"a\" 1}", "missing colon rejected");
    ok &= rejects("{\"a\":1,}", "trailing object comma rejected");
    ok &= rejects("{\"a\":1,\"a\":2}", "duplicate key rejected");
    ok &= rejects("{\"x\":0,\"\\u0078\":1}", "escaped duplicate key rejected");
    ok &= rejects("\"bad\\q\"", "unknown escape rejected");
    ok &= rejects("\"bad\\u12x4\"", "invalid Unicode escape rejected");
    ok &= rejects("\"\\uD800\"", "unpaired high surrogate rejected");
    ok &= rejects("\"\\uDC00\"", "unpaired low surrogate rejected");
    ok &= rejects("\"line\nfeed\"", "raw control character rejected");
    ok &= rejects(std::string("\"\xc0\xaf\"", 4), "overlong UTF-8 rejected");
    ok &= rejects(std::string("\"\xed\xa0\x80\"", 5), "UTF-8 surrogate rejected");
    ok &= rejects(std::string("\"\xf4\x90\x80\x80\"", 6), "out-of-range UTF-8 rejected");

    NeighborJson::Value value;
    std::string error;
    const bool badLocation = !NeighborJson::parse("true\n@", value, error) &&
                             error.find("line 2, column 1") != std::string::npos;
    ok &= expect(badLocation, "diagnostic reports source line and column");
    return ok;
}

bool testLimits() {
    bool ok = true;
    std::string depth32(32, '[');
    depth32 += '0';
    depth32.append(32, ']');
    ok &= expect(parses(depth32), "32 nested levels accepted");
    std::string depth33(33, '[');
    depth33 += '0';
    depth33.append(33, ']');
    ok &= rejects(depth33, "33 nested levels rejected");

    std::string maxString = "\"" + std::string(64u * 1024u, 'x') + "\"";
    ok &= expect(parses(maxString), "64 KiB decoded string accepted");
    maxString.insert(maxString.size() - 1, 1, 'x');
    ok &= rejects(maxString, "string over 64 KiB rejected");

    std::string maxNodes = "[";
    for (std::size_t i = 0; i < 32767u; ++i) {
        if (i != 0) maxNodes += ',';
        maxNodes += '0';
    }
    maxNodes += ']';
    ok &= expect(parses(maxNodes), "32768 values accepted");
    maxNodes.insert(maxNodes.size() - 1, ",0");
    ok &= rejects(maxNodes, "32769 values rejected");

    std::string maxBytes = "0";
    maxBytes.append(1024u * 1024u - 1u, ' ');
    ok &= expect(parses(maxBytes), "1 MiB input accepted");
    maxBytes += ' ';
    ok &= rejects(maxBytes, "input over 1 MiB rejected");
    return ok;
}

} // namespace

int main() {
    bool ok = true;
    ok &= testValuesAndUnicode();
    ok &= testNumbers();
    ok &= testMalformedJson();
    ok &= testLimits();
    std::cout << (ok ? "PASS" : "FAIL") << ": " << checks << " assertions\n";
    return ok ? 0 : 1;
}
