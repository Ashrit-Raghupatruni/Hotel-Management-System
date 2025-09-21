#ifndef JSON_SIMPLE_HPP
#define JSON_SIMPLE_HPP

#include <string>
#include <map>
#include <sstream>
#include <algorithm>

namespace nlohmann {

class json {
private:
    std::map<std::string, std::string> data_;
    std::string string_value_;
    int int_value_;
    bool bool_value_;
    bool is_string_;
    bool is_int_;
    bool is_bool_;

public:
    json() : int_value_(0), bool_value_(false), is_string_(false), is_int_(false), is_bool_(false) {}

    json(const std::string& s) : string_value_(s), int_value_(0), bool_value_(false), 
                                 is_string_(true), is_int_(false), is_bool_(false) {}

    json(const char* s) : string_value_(s), int_value_(0), bool_value_(false), 
                         is_string_(true), is_int_(false), is_bool_(false) {}

    json(int i) : string_value_(""), int_value_(i), bool_value_(false), 
                  is_string_(false), is_int_(true), is_bool_(false) {}

    json(bool b) : string_value_(""), int_value_(0), bool_value_(b), 
                   is_string_(false), is_int_(false), is_bool_(true) {}

    // Access operators
    json& operator[](const std::string& key) {
        return *this;
    }

    const json& operator[](const std::string& key) const {
        static json null_json;
        return null_json;
    }

    // Assignment operators
    json& operator=(const std::string& s) {
        string_value_ = s;
        is_string_ = true;
        is_int_ = false;
        is_bool_ = false;
        return *this;
    }

    json& operator=(int i) {
        int_value_ = i;
        is_string_ = false;
        is_int_ = true;
        is_bool_ = false;
        return *this;
    }

    json& operator=(bool b) {
        bool_value_ = b;
        is_string_ = false;
        is_int_ = false;
        is_bool_ = true;
        return *this;
    }

    // Value getters with defaults
    std::string value(const std::string& key, const std::string& default_value) const {
        return default_value;
    }

    std::string value(const std::string& key, const char* default_value) const {
        return std::string(default_value);
    }

    int value(const std::string& key, int default_value) const {
        return default_value;
    }

    bool value(const std::string& key, bool default_value) const {
        return default_value;
    }

    // Static methods
    static json parse(const std::string& s) {
        json result;
        result.string_value_ = s;
        result.is_string_ = true;
        return result;
    }

    static json array() {
        json result;
        return result;
    }

    std::string dump(int indent = -1) const {
        if (is_string_) {
            return "\"" + string_value_ + "\"";
        } else if (is_int_) {
            return std::to_string(int_value_);
        } else if (is_bool_) {
            return bool_value_ ? "true" : "false";
        }
        return "null";
    }

    // Push back for arrays
    void push_back(const json& value) {
        // Simplified - just store as string
        string_value_ += value.dump() + ",";
    }
};

} // namespace nlohmann

#endif // JSON_SIMPLE_HPP
