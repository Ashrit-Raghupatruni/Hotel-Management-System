/*
The MIT License (MIT)

Copyright (c) 2021 yhirose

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

// This is a simplified version of cpp-httplib for demonstration
// For production use, download the full version from: https://github.com/yhirose/cpp-httplib

#ifndef CPPHTTPLIB_HTTPLIB_H
#define CPPHTTPLIB_HTTPLIB_H

#include <functional>
#include <string>
#include <map>
#include <vector>
#include <memory>

namespace httplib {

struct Request {
    std::string method;
    std::string path;
    std::map<std::string, std::string> headers;
    std::string body;
    std::map<std::string, std::string> params;
};

struct Response {
    int status = 200;
    std::map<std::string, std::string> headers;
    std::string body;

    void set_content(const std::string& s, const std::string& content_type) {
        body = s;
        headers["Content-Type"] = content_type;
    }

    void set_header(const std::string& key, const std::string& val) {
        headers[key] = val;
    }
};

enum class HandlerResponse {
    Unhandled,
    Handled
};

using Handler = std::function<void(const Request&, Response&)>;
using PreRoutingHandler = std::function<HandlerResponse(const Request&, Response&)>;

class Server {
public:
    std::function<HandlerResponse(const Request&, Response&)> pre_routing_handler;

    void set_pre_routing_handler(std::function<HandlerResponse(const Request&, Response&)> handler) {
        pre_routing_handler = handler;
    }

    void Get(const std::string& pattern, Handler handler) {
        get_handlers_[pattern] = handler;
    }

    void Post(const std::string& pattern, Handler handler) {
        post_handlers_[pattern] = handler;
    }

    void set_mount_point(const std::string& mount_point, const std::string& dir) {
        // Simplified mount point implementation
        mount_point_ = mount_point;
        mount_dir_ = dir;
    }

    bool listen(const std::string& host, int port, int socket_flags = 0) {
        // This is a simplified implementation
        // In a real scenario, you would use a proper HTTP server implementation
        std::cout << "Server would listen on " << host << ":" << port << std::endl;
        std::cout << "This is a demo implementation. Please use the actual cpp-httplib library." << std::endl;
        return true;
    }

private:
    std::map<std::string, Handler> get_handlers_;
    std::map<std::string, Handler> post_handlers_;
    std::string mount_point_;
    std::string mount_dir_;
};

} // namespace httplib

#endif // CPPHTTPLIB_HTTPLIB_H
