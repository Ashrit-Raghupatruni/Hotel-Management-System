/*
The MIT License (MIT)

Copyright (c) 2013-2022 Niels Lohmann

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

// This is a simplified version of nlohmann/json for demonstration
// For production use, download the full version from: https://github.com/nlohmann/json

#ifndef NLOHMANN_JSON_HPP
#define NLOHMANN_JSON_HPP

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace nlohmann {

class json {
public:
    enum value_t {
        null,
        boolean,
        number_integer,
        number_unsigned,
        number_float,
        string,
        array,
        object
    };

private:
    value_t type_ = null;
    std::string string_value_;
    double number_value_;
    bool boolean_value_;
    std::vector<json> array_value_;
    std::map<std::string, json> object_value_;

public:
    json() = default;
    json(const std::string& s) : type_(string), string_value_(s) {}
    json(const char* s) : type_(string), string_value_(s) {}
    json(int i) : type_(number_integer), number_value_(i) {}
    json(double d) : type_(number_float), number_value_(d) {}
    json(bool b) : type_(boolean), boolean_value_(b) {}

    // Access operators
    json& operator[](const std::string& key) {
        if (type_ != object) {
            type_ = object;
            object_value_.clear();
        }
        return object_value_[key];
    }

    const json& operator[](const std::string& key) const {
        static json null_json;
        if (type_ == object && object_value_.find(key) != object_value_.end()) {
            return object_value_.at(key);
        }
        return null_json;
    }

    json& operator[](size_t index) {
        if (type_ != array) {
            type_ = array;
            array_value_.clear();
        }
        if (index >= array_value_.size()) {
            array_value_.resize(index + 1);
        }
        return array_value_[index];
    }

    // Value getters
    std::string get<std::string>() const {
        if (type_ == string) return string_value_;
        if (type_ == number_integer || type_ == number_float) {
            std::ostringstream oss;
            oss << number_value_;
            return oss.str();
        }
        return "";
    }

    int get<int>() const {
        if (type_ == number_integer || type_ == number_float) return static_cast<int>(number_value_);
        if (type_ == boolean) return boolean_value_ ? 1 : 0;
        return 0;
    }

    double get<double>() const {
        if (type_ == number_integer || type_ == number_float || type_ == number_unsigned) return number_value_;
        if (type_ == boolean) return boolean_value_ ? 1.0 : 0.0;
        return 0.0;
    }

    bool get<bool>() const {
        if (type_ == boolean) return boolean_value_;
        if (type_ == number_integer || type_ == number_float) return number_value_ != 0;
        if (type_ == string) return !string_value_.empty();
        return false;
    }

    // Template value getter with default
    template<typename T>
    T value(const std::string& key, const T& default_value) const {
        if (type_ == object && object_value_.find(key) != object_value_.end()) {
            return object_value_.at(key).get<T>();
        }
        return default_value;
    }

    // Overload for string default value
    std::string value(const std::string& key, const char* default_value) const {
        if (type_ == object && object_value_.find(key) != object_value_.end()) {
            return object_value_.at(key).get<std::string>();
        }
        return std::string(default_value);
    }

    // Overload for boolean default value
    bool value(const std::string& key, bool default_value) const {
        if (type_ == object && object_value_.find(key) != object_value_.end()) {
            return object_value_.at(key).get<bool>();
        }
        return default_value;
    }

    // Overload for int default value
    int value(const std::string& key, int default_value) const {
        if (type_ == object && object_value_.find(key) != object_value_.end()) {
            return object_value_.at(key).get<int>();
        }
        return default_value;
    }

    // Array methods
    void push_back(const json& value) {
        if (type_ != array) {
            type_ = array;
            array_value_.clear();
        }
        array_value_.push_back(value);
    }

    size_t size() const {
        switch (type_) {
            case array: return array_value_.size();
            case object: return object_value_.size();
            case string: return string_value_.length();
            default: return 0;
        }
    }

    // Static methods
    static json parse(const std::string& s) {
        // This is a very simplified JSON parser
        // For production use, use the full nlohmann/json library
        json result;
        
        // Remove whitespace
        std::string trimmed = s;
        trimmed.erase(std::remove_if(trimmed.begin(), trimmed.end(), ::isspace), trimmed.end());
        
        if (trimmed == "null") {
            result.type_ = null;
        } else if (trimmed == "true") {
            result.type_ = boolean;
            result.boolean_value_ = true;
        } else if (trimmed == "false") {
            result.type_ = boolean;
            result.boolean_value_ = false;
        } else if (trimmed.front() == '"' && trimmed.back() == '"') {
            result.type_ = string;
            result.string_value_ = trimmed.substr(1, trimmed.length() - 2);
        } else if (trimmed.front() == '{' && trimmed.back() == '}') {
            // Very basic object parsing
            result.type_ = object;
            // This is a simplified implementation
            // In reality, you'd need a proper JSON parser
        } else {
            try {
                result.type_ = number_integer;
                result.number_value_ = std::stoi(trimmed);
            } catch (...) {
                try {
                    result.type_ = number_float;
                    result.number_value_ = std::stod(trimmed);
                } catch (...) {
                    result.type_ = string;
                    result.string_value_ = trimmed;
                }
            }
        }
        return result;
    }

    // Static array method
    static json array() {
        json result;
        result.type_ = array;
        return result;
    }

    std::string dump(int indent = -1) const {
        switch (type_) {
            case null: return "null";
            case boolean: return boolean_value_ ? "true" : "false";
            case number_integer:
            case number_float: {
                std::ostringstream oss;
                oss << number_value_;
                return oss.str();
            }
            case string: return "\"" + string_value_ + "\"";
            case array: {
                std::string result = "[";
                for (size_t i = 0; i < array_value_.size(); ++i) {
                    if (i > 0) result += ",";
                    result += array_value_[i].dump(indent);
                }
                result += "]";
                return result;
            }
            case object: {
                std::string result = "{";
                bool first = true;
                for (const auto& pair : object_value_) {
                    if (!first) result += ",";
                    result += "\"" + pair.first + "\":" + pair.second.dump(indent);
                    first = false;
                }
                result += "}";
                return result;
            }
            default: return "null";
        }
    }
};

} // namespace nlohmann

#endif // NLOHMANN_JSON_HPP

