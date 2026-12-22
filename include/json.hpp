#ifndef JSON_HPP
#define JSON_HPP

// Minimal JSON type written for this project: flat objects with string, number and
// boolean values. Its interface mirrors a small part of nlohmann/json, but it is not
// that library.

#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <memory>
#include <cstdio>
#include <stdexcept>

namespace nlohmann {

class json {
private:
    enum class Type {
        null_type,
        object_type,
        array_type,
        string_type,
        number_type,
        boolean_type
    };
    
    Type type = Type::null_type;
    std::map<std::string, json> object_value;
    std::vector<json> array_value;
    std::string string_value;
    double number_value = 0;
    bool boolean_value = false;

    static void skip_space(const std::string& s, size_t& pos) {
        while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\n' || s[pos] == '\r')) ++pos;
    }

    static void expect(const std::string& s, size_t& pos, char c) {
        skip_space(s, pos);
        if (pos >= s.size() || s[pos] != c)
            throw std::runtime_error(std::string("Invalid JSON: expected '") + c + "'");
        ++pos;
    }

    static unsigned parse_hex4(const std::string& s, size_t& pos) {
        if (pos + 4 > s.size()) throw std::runtime_error("Invalid JSON: bad \\u escape");
        unsigned code = static_cast<unsigned>(std::stoul(s.substr(pos, 4), nullptr, 16));
        pos += 4;
        return code;
    }

    static void append_utf8(std::string& out, unsigned cp) {
        if (cp < 0x80) {
            out += static_cast<char>(cp);
        } else if (cp < 0x800) {
            out += static_cast<char>(0xC0 | (cp >> 6));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else if (cp < 0x10000) {
            out += static_cast<char>(0xE0 | (cp >> 12));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            out += static_cast<char>(0xF0 | (cp >> 18));
            out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }

    static std::string parse_string(const std::string& s, size_t& pos) {
        expect(s, pos, '"');
        std::string out;
        while (pos < s.size()) {
            char c = s[pos++];
            if (c == '"') return out;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (pos >= s.size()) break;
            char escape = s[pos++];
            switch (escape) {
                case 'n': out += '\n'; break;
                case 't': out += '\t'; break;
                case 'r': out += '\r'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'u': {
                    unsigned cp = parse_hex4(s, pos);
                    if (cp >= 0xD800 && cp < 0xDC00 && s.compare(pos, 2, "\\u") == 0) {
                        pos += 2;
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (parse_hex4(s, pos) - 0xDC00);
                    }
                    append_utf8(out, cp);
                    break;
                }
                default: out += escape;
            }
        }
        throw std::runtime_error("Invalid JSON: unterminated string");
    }

    static json parse_value(const std::string& s, size_t& pos) {
        if (pos < s.size() && s[pos] == '"') return json(parse_string(s, pos));
        size_t end = s.find_first_of(",} \t\r\n", pos);
        if (end == std::string::npos) throw std::runtime_error("Invalid JSON: unterminated value");
        std::string token = s.substr(pos, end - pos);
        pos = end;
        if (token == "true") return json(true);
        if (token == "false") return json(false);
        if (token == "null") return json();
        return json(std::stod(token));
    }

    static std::string quote(const std::string& s) {
        std::string out = "\"";
        for (char c : s) {
            switch (c) {
                case '"': out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\n': out += "\\n"; break;
                case '\r': out += "\\r"; break;
                case '\t': out += "\\t"; break;
                default:
                    if (static_cast<unsigned char>(c) < 0x20) {
                        char escaped[7];
                        std::snprintf(escaped, sizeof(escaped), "\\u%04x", c);
                        out += escaped;
                    } else {
                        out += c;
                    }
            }
        }
        return out + "\"";
    }

public:
    json() = default;
    
    json(const std::string& s) : type(Type::string_type), string_value(s) {}
    json(const char* s) : type(Type::string_type), string_value(s) {}
    json(double n) : type(Type::number_type), number_value(n) {}
    json(int n) : type(Type::number_type), number_value(n) {}
    json(bool b) : type(Type::boolean_type), boolean_value(b) {}
    
    json& operator=(const std::string& s) {
        type = Type::string_type;
        string_value = s;
        return *this;
    }
    
    json& operator=(const char* s) {
        type = Type::string_type;
        string_value = s;
        return *this;
    }
    
    json& operator=(double n) {
        type = Type::number_type;
        number_value = n;
        return *this;
    }
    
    json& operator=(int n) {
        type = Type::number_type;
        number_value = n;
        return *this;
    }
    
    json& operator=(bool b) {
        type = Type::boolean_type;
        boolean_value = b;
        return *this;
    }
    
    json& operator[](const std::string& key) {
        if (type == Type::null_type) {
            type = Type::object_type;
        }
        return object_value[key];
    }
    
    json& operator[](const char* key) {
        return operator[](std::string(key));
    }
    
    json& operator[](size_t index) {
        if (type == Type::null_type) {
            type = Type::array_type;
        }
        if (array_value.size() <= index) {
            array_value.resize(index + 1);
        }
        return array_value[index];
    }
    
    static json parse(const std::string& str) {
        json result;
        result.type = Type::object_type;
        size_t pos = 0;

        expect(str, pos, '{');
        skip_space(str, pos);
        if (pos < str.size() && str[pos] == '}') return result;

        while (true) {
            std::string key = parse_string(str, pos);
            expect(str, pos, ':');
            skip_space(str, pos);
            result.object_value[key] = parse_value(str, pos);
            skip_space(str, pos);
            if (pos < str.size() && str[pos] == ',') {
                ++pos;
                continue;
            }
            expect(str, pos, '}');
            return result;
        }
    }
    
    std::string dump() const {
        std::ostringstream oss;
        
        if (type == Type::object_type) {
            oss << "{";
            bool first = true;
            for (const auto& [key, val] : object_value) {
                if (!first) oss << ",";
                oss << quote(key) << ":" << val.dump();
                first = false;
            }
            oss << "}";
        } else if (type == Type::array_type) {
            oss << "[";
            for (size_t i = 0; i < array_value.size(); ++i) {
                if (i > 0) oss << ",";
                oss << array_value[i].dump();
            }
            oss << "]";
        } else if (type == Type::string_type) {
            oss << quote(string_value);
        } else if (type == Type::number_type) {
            oss << number_value;
        } else if (type == Type::boolean_type) {
            oss << (boolean_value ? "true" : "false");
        } else {
            oss << "null";
        }
        
        return oss.str();
    }
    
    operator std::string() const {
        if (type == Type::string_type) {
            return string_value;
        }
        return dump();
    }
    
    operator double() const {
        return number_value;
    }
    
    operator int() const {
        return static_cast<int>(number_value);
    }
    
    operator bool() const {
        return boolean_value;
    }
};

} 

#endif 
