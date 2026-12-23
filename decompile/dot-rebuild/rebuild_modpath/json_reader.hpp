// Copy of source/mod/second-neighbor/JsonReader.h, so that the rebuild has no
// dependency outside its own rebuild_* folders. Same limits, same errors.
#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace NeighborJson {

enum class Type { Null, Bool, Number, String, Array, Object };

struct Value {
    Type type = Type::Null;
    std::string text;
    std::vector<Value> array;
    std::map<std::string, Value> object;
};

namespace detail {

constexpr std::size_t MaxBytes = 1024u * 1024u;
constexpr std::size_t MaxStringBytes = 64u * 1024u;
constexpr std::size_t MaxNodes = 32768u;
constexpr std::size_t MaxDepth = 32u;

inline bool validUtf8(const std::string& input, std::size_t& bad) {
    const auto* bytes = reinterpret_cast<const unsigned char*>(input.data());
    for (std::size_t i = 0; i < input.size();) {
        const unsigned char first = bytes[i];
        if (first <= 0x7fu) {
            ++i;
            continue;
        }

        std::size_t count = 0;
        unsigned char secondMin = 0x80u;
        unsigned char secondMax = 0xbfu;
        if (first >= 0xc2u && first <= 0xdfu) {
            count = 2;
        } else if (first >= 0xe0u && first <= 0xefu) {
            count = 3;
            if (first == 0xe0u) secondMin = 0xa0u;
            if (first == 0xedu) secondMax = 0x9fu;
        } else if (first >= 0xf0u && first <= 0xf4u) {
            count = 4;
            if (first == 0xf0u) secondMin = 0x90u;
            if (first == 0xf4u) secondMax = 0x8fu;
        } else {
            bad = i;
            return false;
        }

        if (input.size() - i < count) {
            bad = i;
            return false;
        }
        if (bytes[i + 1] < secondMin || bytes[i + 1] > secondMax) {
            bad = i + 1;
            return false;
        }
        for (std::size_t j = 2; j < count; ++j) {
            if (bytes[i + j] < 0x80u || bytes[i + j] > 0xbfu) {
                bad = i + j;
                return false;
            }
        }
        i += count;
    }
    return true;
}

class Parser {
public:
    Parser(const std::string& input, std::string& error)
        : input_(input), error_(error) {}

    bool run(Value& result) {
        if (input_.size() > MaxBytes) return failAt(0, "input exceeds 1 MiB");

        std::size_t badUtf8 = 0;
        if (!validUtf8(input_, badUtf8)) return failAt(badUtf8, "invalid UTF-8");

        if (input_.size() >= 3 &&
            static_cast<unsigned char>(input_[0]) == 0xefu &&
            static_cast<unsigned char>(input_[1]) == 0xbbu &&
            static_cast<unsigned char>(input_[2]) == 0xbfu) {
            pos_ = 3;
        }

        skipWhitespace();
        if (!parseValue(result, 0)) return false;
        skipWhitespace();
        if (pos_ != input_.size()) return fail("trailing characters after JSON value");
        return true;
    }

    bool failAt(std::size_t at, const char* message) {
        if (error_.empty()) {
            std::size_t line = 1;
            std::size_t column = 1;
            const std::size_t end = at < input_.size() ? at : input_.size();
            for (std::size_t i = 0; i < end; ++i) {
                const unsigned char ch = static_cast<unsigned char>(input_[i]);
                if (ch == '\n') {
                    ++line;
                    column = 1;
                } else if ((ch & 0xc0u) != 0x80u) {
                    ++column;
                }
            }
            error_ = "line " + std::to_string(line) + ", column " +
                     std::to_string(column) + ": " + message;
        }
        return false;
    }

private:
    bool fail(const char* message) { return failAt(pos_, message); }

    void skipWhitespace() {
        while (pos_ < input_.size()) {
            const char ch = input_[pos_];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') break;
            ++pos_;
        }
    }

    bool parseValue(Value& value, std::size_t depth) {
        skipWhitespace();
        if (depth > MaxDepth) return fail("nesting exceeds 32 levels");
        if (pos_ == input_.size()) return fail("expected a JSON value");
        if (++nodes_ > MaxNodes) return fail("JSON value count exceeds 32768");

        const char ch = input_[pos_];
        if (ch == 'n') return parseLiteral("null", Type::Null, value);
        if (ch == 't') return parseLiteral("true", Type::Bool, value);
        if (ch == 'f') return parseLiteral("false", Type::Bool, value);
        if (ch == '"') {
            value.type = Type::String;
            return parseString(value.text);
        }
        if (ch == '[') return parseArray(value, depth);
        if (ch == '{') return parseObject(value, depth);
        if (ch == '-' || (ch >= '0' && ch <= '9')) return parseNumber(value);
        return fail("expected a JSON value");
    }

    bool parseLiteral(const char* literal, Type type, Value& value) {
        std::size_t i = 0;
        while (literal[i] != '\0') {
            if (pos_ + i == input_.size() || input_[pos_ + i] != literal[i]) {
                return fail("invalid JSON literal");
            }
            ++i;
        }
        value.type = type;
        if (type == Type::Bool) value.text.assign(literal);
        pos_ += i;
        return true;
    }

    bool parseArray(Value& value, std::size_t depth) {
        value.type = Type::Array;
        ++pos_;
        skipWhitespace();
        if (consume(']')) return true;

        for (;;) {
            Value child;
            if (!parseValue(child, depth + 1)) return false;
            value.array.push_back(std::move(child));
            skipWhitespace();
            if (consume(']')) return true;
            if (!consume(',')) return fail("expected ',' or ']' in array");
            skipWhitespace();
        }
    }

    bool parseObject(Value& value, std::size_t depth) {
        value.type = Type::Object;
        ++pos_;
        skipWhitespace();
        if (consume('}')) return true;

        for (;;) {
            if (pos_ == input_.size() || input_[pos_] != '"') {
                return fail("expected a quoted object key");
            }
            const std::size_t keyStart = pos_;
            std::string key;
            if (!parseString(key)) return false;
            skipWhitespace();
            if (!consume(':')) return fail("expected ':' after object key");

            Value member;
            if (!parseValue(member, depth + 1)) return false;
            const auto inserted = value.object.emplace(std::move(key), std::move(member));
            if (!inserted.second) return failAt(keyStart, "duplicate object key");

            skipWhitespace();
            if (consume('}')) return true;
            if (!consume(',')) return fail("expected ',' or '}' in object");
            skipWhitespace();
        }
    }

    bool parseString(std::string& output) {
        if (!consume('"')) return fail("expected string");
        output.clear();
        while (pos_ < input_.size()) {
            const unsigned char ch = static_cast<unsigned char>(input_[pos_++]);
            if (ch == '"') return true;
            if (ch < 0x20u) return fail("unescaped control character in string");
            if (ch != '\\') {
                if (!appendByte(output, static_cast<char>(ch))) {
                    return fail("string exceeds 64 KiB");
                }
                continue;
            }
            if (pos_ == input_.size()) return fail("incomplete string escape");

            const char escaped = input_[pos_++];
            switch (escaped) {
            case '"': if (!appendByte(output, '"')) return fail("string exceeds 64 KiB"); break;
            case '\\': if (!appendByte(output, '\\')) return fail("string exceeds 64 KiB"); break;
            case '/': if (!appendByte(output, '/')) return fail("string exceeds 64 KiB"); break;
            case 'b': if (!appendByte(output, '\b')) return fail("string exceeds 64 KiB"); break;
            case 'f': if (!appendByte(output, '\f')) return fail("string exceeds 64 KiB"); break;
            case 'n': if (!appendByte(output, '\n')) return fail("string exceeds 64 KiB"); break;
            case 'r': if (!appendByte(output, '\r')) return fail("string exceeds 64 KiB"); break;
            case 't': if (!appendByte(output, '\t')) return fail("string exceeds 64 KiB"); break;
            case 'u': {
                unsigned int codepoint = 0;
                if (!readHex4(codepoint)) return false;
                if (codepoint >= 0xd800u && codepoint <= 0xdbffu) {
                    if (input_.size() - pos_ < 6 || input_[pos_] != '\\' || input_[pos_ + 1] != 'u') {
                        return fail("high surrogate without a low surrogate");
                    }
                    pos_ += 2;
                    unsigned int low = 0;
                    if (!readHex4(low)) return false;
                    if (low < 0xdc00u || low > 0xdfffu) {
                        return fail("invalid low surrogate");
                    }
                    codepoint = 0x10000u + ((codepoint - 0xd800u) << 10) + (low - 0xdc00u);
                } else if (codepoint >= 0xdc00u && codepoint <= 0xdfffu) {
                    return fail("low surrogate without a high surrogate");
                }
                if (!appendCodepoint(output, codepoint)) return fail("string exceeds 64 KiB");
                break;
            }
            default: return fail("invalid string escape");
            }
        }
        return fail("unterminated string");
    }

    bool parseNumber(Value& value) {
        const std::size_t start = pos_;
        if (consume('-') && pos_ == input_.size()) return fail("incomplete number");

        if (consume('0')) {
            if (isDigit(peek())) return fail("leading zero in number");
        } else {
            if (!isOneToNine(peek())) return fail("expected digit in number");
            do { ++pos_; } while (isDigit(peek()));
        }

        if (consume('.')) {
            if (!isDigit(peek())) return fail("expected digit after decimal point");
            do { ++pos_; } while (isDigit(peek()));
        }
        if (consume('e') || consume('E')) {
            consume('+') || consume('-');
            if (!isDigit(peek())) return fail("expected exponent digits");
            do { ++pos_; } while (isDigit(peek()));
        }

        value.type = Type::Number;
        value.text.assign(input_, start, pos_ - start);
        return true;
    }

    bool readHex4(unsigned int& value) {
        if (input_.size() - pos_ < 4) return fail("incomplete Unicode escape");
        value = 0;
        for (unsigned int i = 0; i < 4; ++i) {
            const char ch = input_[pos_++];
            unsigned int digit = 0;
            if (ch >= '0' && ch <= '9') digit = static_cast<unsigned int>(ch - '0');
            else if (ch >= 'a' && ch <= 'f') digit = static_cast<unsigned int>(ch - 'a') + 10u;
            else if (ch >= 'A' && ch <= 'F') digit = static_cast<unsigned int>(ch - 'A') + 10u;
            else return fail("invalid Unicode escape");
            value = (value << 4) | digit;
        }
        return true;
    }

    bool appendCodepoint(std::string& output, unsigned int codepoint) {
        if (codepoint <= 0x7fu) return appendByte(output, static_cast<char>(codepoint));
        if (codepoint <= 0x7ffu) {
            return appendByte(output, static_cast<char>(0xc0u | (codepoint >> 6))) &&
                   appendByte(output, static_cast<char>(0x80u | (codepoint & 0x3fu)));
        }
        if (codepoint <= 0xffffu) {
            return appendByte(output, static_cast<char>(0xe0u | (codepoint >> 12))) &&
                   appendByte(output, static_cast<char>(0x80u | ((codepoint >> 6) & 0x3fu))) &&
                   appendByte(output, static_cast<char>(0x80u | (codepoint & 0x3fu)));
        }
        return appendByte(output, static_cast<char>(0xf0u | (codepoint >> 18))) &&
               appendByte(output, static_cast<char>(0x80u | ((codepoint >> 12) & 0x3fu))) &&
               appendByte(output, static_cast<char>(0x80u | ((codepoint >> 6) & 0x3fu))) &&
               appendByte(output, static_cast<char>(0x80u | (codepoint & 0x3fu)));
    }

    bool appendByte(std::string& output, char byte) {
        if (output.size() == MaxStringBytes) return false;
        output.push_back(byte);
        return true;
    }

    bool consume(char ch) {
        if (pos_ < input_.size() && input_[pos_] == ch) {
            ++pos_;
            return true;
        }
        return false;
    }

    char peek() const { return pos_ < input_.size() ? input_[pos_] : '\0'; }
    static bool isDigit(char ch) { return ch >= '0' && ch <= '9'; }
    static bool isOneToNine(char ch) { return ch >= '1' && ch <= '9'; }

    const std::string& input_;
    std::string& error_;
    std::size_t pos_ = 0;
    std::size_t nodes_ = 0;
};

} // namespace detail

inline bool parse(const std::string& input, Value& output, std::string& error) {
    error.clear();
    try {
        Value parsed;
        detail::Parser parser(input, error);
        if (!parser.run(parsed)) return false;
        output = std::move(parsed);
        return true;
    } catch (...) {
        error = "line 1, column 1: parser could not allocate memory";
        return false;
    }
}

} // namespace NeighborJson
