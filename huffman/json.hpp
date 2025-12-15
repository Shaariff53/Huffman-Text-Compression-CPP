#ifndef JSON_HPP
#define JSON_HPP

#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <memory>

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
        
        
        std::string trimmed = str;
        if (!trimmed.empty() && trimmed[0] == '{') {
            trimmed = trimmed.substr(1);
        }
        if (!trimmed.empty() && trimmed.back() == '}') {
            trimmed = trimmed.substr(0, trimmed.length() - 1);
        }
        
        size_t pos = 0;
        while (pos < trimmed.length()) {
            size_t quote_start = trimmed.find('"', pos);
            if (quote_start == std::string::npos) break;
            
            size_t quote_end = trimmed.find('"', quote_start + 1);
            if (quote_end == std::string::npos) break;
            
            std::string key = trimmed.substr(quote_start + 1, quote_end - quote_start - 1);
            
            size_t colon = trimmed.find(':', quote_end);
            if (colon == std::string::npos) break;
            
            size_t value_start = trimmed.find_first_not_of(" \t", colon + 1);
            size_t value_end = trimmed.find(',', value_start);
            if (value_end == std::string::npos) {
                value_end = trimmed.length();
            }
            
            std::string value_str = trimmed.substr(value_start, value_end - value_start);
            json value;
            
            if (value_str[0] == '"') {
                value.type = Type::string_type;
                value.string_value = value_str.substr(1, value_str.length() - 2);
            } else if (value_str == "true") {
                value.type = Type::boolean_type;
                value.boolean_value = true;
            } else if (value_str == "false") {
                value.type = Type::boolean_type;
                value.boolean_value = false;
            } else {
                value.type = Type::number_type;
                value.number_value = std::stod(value_str);
            }
            
            result.object_value[key] = value;
            pos = value_end + 1;
        }
        
        return result;
    }
    
    std::string dump() const {
        std::ostringstream oss;
        
        if (type == Type::object_type) {
            oss << "{";
            bool first = true;
            for (const auto& [key, val] : object_value) {
                if (!first) oss << ",";
                oss << "\"" << key << "\":" << val.dump();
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
            oss << "\"" << string_value << "\"";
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
