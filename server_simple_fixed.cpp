#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <map>
#include <algorithm>
#include <fstream>
#include "json_simple.hpp"

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

using namespace std;
using json = nlohmann::json;

struct Reservation {
    string fullName;
    string contactNumber;
    string emailAddress;
    string idProof;
    int reservationID;
    string checkInDate;
    string checkInTime;
    string checkOutDate;
    string checkOutTime;
    int numberOfNights;
    int adults;
    int children;
    string roomType;
    int roomNumber;
    string paymentMethod;
    int advanceDeposit;
    string billingAddress;
    bool earlyCheckIn;
    bool lateCheckOut;
    bool accessibilityRequirements;
    bool extraBed;
    bool babyCot;
    string mealPreference;
    int totalAmount;
    bool isBooked;
};

class HotelManagement {
private:
    vector<Reservation> reservations;
    int totalRevenue = 0;

    int generateReservationID() {
        return rand() % 9000 + 1000;
    }

    int generateRoomNumber() {
        return rand() % 100 + 1;
    }

    int calculateAmount(string roomType, int days) {
        int pricePerNight = 0;
        if (roomType == "Single") pricePerNight = 100;
        else if (roomType == "Double") pricePerNight = 150;
        else if (roomType == "Suite") pricePerNight = 200;
        else if (roomType == "Deluxe") pricePerNight = 300;
        return pricePerNight * days;
    }

public:
    string bookRoom(const string& jsonData) {
        try {
            Reservation res;
            res.reservationID = generateReservationID();

            map<string, string> data = parseJSON(jsonData);
            
            res.fullName = data["fullName"];
            res.contactNumber = data["contactNumber"];
            res.emailAddress = data["emailAddress"];
            res.idProof = data["idProof"];
            res.checkInDate = data["checkInDate"];
            res.checkInTime = data["checkInTime"];
            res.checkOutDate = data["checkOutDate"];
            res.checkOutTime = data["checkOutTime"];
            res.numberOfNights = stoi(data["numberOfNights"]);
            res.adults = stoi(data["adults"]);
            res.children = stoi(data["children"]);
            res.roomType = data["roomType"];
            res.paymentMethod = data["paymentMethod"];
            res.advanceDeposit = stoi(data["advanceDeposit"]);
            res.billingAddress = data["billingAddress"];
            res.earlyCheckIn = (data["earlyCheckIn"] == "true");
            res.lateCheckOut = (data["lateCheckOut"] == "true");
            res.accessibilityRequirements = (data["accessibilityRequirements"] == "true");
            res.extraBed = (data["extraBed"] == "true");
            res.babyCot = (data["babyCot"] == "true");
            res.mealPreference = data["mealPreference"];

            res.totalAmount = calculateAmount(res.roomType, res.numberOfNights);
            res.roomNumber = generateRoomNumber();
            res.isBooked = true;
            
            reservations.push_back(res);
            totalRevenue += res.totalAmount;

            stringstream response;
            response << "{"
                     << "\"success\":true,"
                     << "\"message\":\"Room booked successfully\","
                     << "\"reservationID\":" << res.reservationID << ","
                     << "\"roomNumber\":" << res.roomNumber << ","
                     << "\"totalAmount\":" << res.totalAmount << ","
                     << "\"advanceDeposit\":" << res.advanceDeposit << ","
                     << "\"remainingBalance\":" << (res.totalAmount - res.advanceDeposit)
                     << "}";

            return response.str();
        } catch (const exception& e) {
            return "{\"success\":false,\"message\":\"Error booking room\"}";
        }
    }

    string viewReservations() {
        stringstream response;
        response << "{\"success\":true,\"reservations\":[";
        
        for (size_t i = 0; i < reservations.size(); i++) {
            const auto& res = reservations[i];
            if (i > 0) response << ",";
            response << "{"
                     << "\"reservationID\":" << res.reservationID << ","
                     << "\"fullName\":\"" << res.fullName << "\","
                     << "\"contactNumber\":\"" << res.contactNumber << "\","
                     << "\"emailAddress\":\"" << res.emailAddress << "\","
                     << "\"checkInDate\":\"" << res.checkInDate << "\","
                     << "\"checkOutDate\":\"" << res.checkOutDate << "\","
                     << "\"numberOfNights\":" << res.numberOfNights << ","
                     << "\"adults\":" << res.adults << ","
                     << "\"children\":" << res.children << ","
                     << "\"roomType\":\"" << res.roomType << "\","
                     << "\"roomNumber\":" << res.roomNumber << ","
                     << "\"totalAmount\":" << res.totalAmount << ","
                     << "\"isBooked\":" << (res.isBooked ? "true" : "false")
                     << "}";
        }
        response << "]}";
        return response.str();
    }

    string cancelReservation(int reservationID) {
        for (auto& res : reservations) {
            if (res.reservationID == reservationID) {
                if (!res.isBooked) {
                    return "{\"success\":false,\"message\":\"Reservation already cancelled\"}";
                }
                res.isBooked = false;
                totalRevenue -= res.totalAmount;
                return "{\"success\":true,\"message\":\"Reservation cancelled successfully\",\"refundAmount\":" + to_string(res.totalAmount - res.advanceDeposit) + "}";
            }
        }
        return "{\"success\":false,\"message\":\"Reservation ID not found\"}";
    }

    string checkRoomAvailability() {
        int availableRooms = 50;
        for (const auto& res : reservations) {
            if (res.isBooked) {
                availableRooms--;
            }
        }

        stringstream response;
        response << "{"
                 << "\"success\":true,"
                 << "\"availableRooms\":" << availableRooms << ","
                 << "\"totalRooms\":50,"
                 << "\"occupiedRooms\":" << (50 - availableRooms)
                 << "}";
        return response.str();
    }

    string viewRevenue() {
        int activeReservations = 0;
        for (const auto& res : reservations) {
            if (res.isBooked) {
                activeReservations++;
            }
        }

        stringstream response;
        response << "{"
                 << "\"success\":true,"
                 << "\"totalRevenue\":" << totalRevenue << ","
                 << "\"activeReservations\":" << activeReservations
                 << "}";
        return response.str();
    }

    void addSampleData() {
        Reservation sample;
        sample.reservationID = 1234;
        sample.fullName = "John Doe";
        sample.contactNumber = "1234567890";
        sample.emailAddress = "john@example.com";
        sample.checkInDate = "2024-01-15";
        sample.checkOutDate = "2024-01-17";
        sample.numberOfNights = 2;
        sample.adults = 2;
        sample.children = 0;
        sample.roomType = "Deluxe";
        sample.roomNumber = 101;
        sample.totalAmount = 600;
        sample.isBooked = true;
        
        reservations.push_back(sample);
        totalRevenue += sample.totalAmount;
    }

private:
    map<string, string> parseJSON(const string& json) {
        map<string, string> result;
        string data = json;
        
        data.erase(remove_if(data.begin(), data.end(), ::isspace), data.end());
        
        size_t pos = 1;
        while (pos < data.length() - 1) {
            size_t keyStart = data.find('"', pos);
            if (keyStart == string::npos) break;
            
            size_t keyEnd = data.find('"', keyStart + 1);
            if (keyEnd == string::npos) break;
            
            string key = data.substr(keyStart + 1, keyEnd - keyStart - 1);
            
            size_t valueStart = data.find(':', keyEnd);
            if (valueStart == string::npos) break;
            
            size_t valueEnd = data.find(',', valueStart);
            if (valueEnd == string::npos) valueEnd = data.find('}', valueStart);
            if (valueEnd == string::npos) break;
            
            string value = data.substr(valueStart + 1, valueEnd - valueStart - 1);
            
            if (value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.length() - 2);
            }
            
            result[key] = value;
            pos = valueEnd + 1;
        }
        
        return result;
    }
};

class SimpleHTTPServer {
private:
    HotelManagement hotel;
    int port;
    int server_socket;

public:
    SimpleHTTPServer(int p) : port(p), server_socket(-1) {
        hotel.addSampleData();
    }

    bool start() {
        #ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            cerr << "WSAStartup failed" << endl;
            return false;
        }
        #endif

        server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket < 0) {
            cerr << "Failed to create socket" << endl;
            return false;
        }

        int opt = 1;
        #ifdef _WIN32
        setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
        #else
        setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        #endif

        struct sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port);

        if (bind(server_socket, (struct sockaddr*)&address, sizeof(address)) < 0) {
            cerr << "Failed to bind socket" << endl;
            return false;
        }

        if (listen(server_socket, 3) < 0) {
            cerr << "Failed to listen" << endl;
            return false;
        }

        cout << "Hotel Management HTTP Server running on http://localhost:" << port << endl;
        cout << "Available endpoints:" << endl;
        cout << "  GET  /availability  - Check room availability" << endl;
        cout << "  GET  /reservations  - View all reservations" << endl;
        cout << "  GET  /revenue       - View total revenue" << endl;
        cout << "  POST /book          - Book a room" << endl;
        cout << "  POST /cancel        - Cancel a reservation" << endl;
        cout << "  GET  /1.html        - Hotel booking form" << endl;
        cout << "  GET  /styles.css    - CSS styles" << endl;
        cout << "  GET  /script.js     - JavaScript" << endl;
        cout << endl;
        cout << "Open your browser to: http://localhost:" << port << "/1.html" << endl;
        cout << "Press Ctrl+C to stop the server" << endl << endl;

        return true;
    }

    void run() {
        while (true) {
            struct sockaddr_in client_address;
            socklen_t client_len = sizeof(client_address);
            
            int client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_len);
            if (client_socket < 0) {
                continue;
            }

            handleClient(client_socket);
        }
    }

private:
    void handleClient(int client_socket) {
        char buffer[4096] = {0};
        int bytes_received = recv(client_socket, buffer, 4096, 0);
        
        if (bytes_received <= 0) {
            #ifdef _WIN32
            closesocket(client_socket);
            #else
            close(client_socket);
            #endif
            return;
        }

        string request(buffer);
        string response = processRequest(request);

        send(client_socket, response.c_str(), response.length(), 0);
        
        #ifdef _WIN32
        closesocket(client_socket);
        #else
        close(client_socket);
        #endif
    }

    string processRequest(const string& request) {
        cout << "Request received: " << request.substr(0, min(100, (int)request.length())) << "..." << endl;
        
        string method, path;
        istringstream request_stream(request);
        request_stream >> method >> path;

        // CORS headers
        string headers = "HTTP/1.1 200 OK\r\n";
        headers += "Access-Control-Allow-Origin: *\r\n";
        headers += "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
        headers += "Access-Control-Allow-Headers: Content-Type\r\n";

        if (method == "OPTIONS") {
            headers += "Content-Length: 0\r\n\r\n";
            return headers;
        }

        // Handle different endpoints
        if (path == "/availability") {
            headers += "Content-Type: application/json\r\n\r\n";
            return headers + hotel.checkRoomAvailability();
        }
        else if (path == "/reservations") {
            headers += "Content-Type: application/json\r\n\r\n";
            return headers + hotel.viewReservations();
        }
        else if (path == "/revenue") {
            headers += "Content-Type: application/json\r\n\r\n";
            return headers + hotel.viewRevenue();
        }
        else if (path == "/book" && method == "POST") {
            size_t bodyStart = request.find("\r\n\r\n");
            if (bodyStart != string::npos) {
                string body = request.substr(bodyStart + 4);
                headers += "Content-Type: application/json\r\n\r\n";
                return headers + hotel.bookRoom(body);
            }
            headers += "Content-Type: application/json\r\n\r\n";
            return headers + "{\"success\":false,\"message\":\"No data provided\"}";
        }
        else if (path == "/cancel" && method == "POST") {
            size_t bodyStart = request.find("\r\n\r\n");
            if (bodyStart != string::npos) {
                string body = request.substr(bodyStart + 4);
                map<string, string> data = parseJSON(body);
                int id = stoi(data["reservationID"]);
                headers += "Content-Type: application/json\r\n\r\n";
                return headers + hotel.cancelReservation(id);
            }
            headers += "Content-Type: application/json\r\n\r\n";
            return headers + "{\"success\":false,\"message\":\"No data provided\"}";
        }
        else if (path == "/1.html" || path == "/") {
            return serveHTML();
        }
        else if (path == "/styles.css") {
            return serveCSS();
        }
        else if (path == "/script.js") {
            return serveJS();
        }
        else {
            headers += "Content-Type: application/json\r\n\r\n";
            return headers + "{\"success\":false,\"message\":\"Endpoint not found: " + path + "\"}";
        }
    }

    string serveHTML() {
        string html = "HTTP/1.1 200 OK\r\n";
        html += "Content-Type: text/html\r\n\r\n";
        
        ifstream file("1.html");
        if (file.is_open()) {
            string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
            html += content;
            file.close();
        } else {
            html += "<h1>Hotel Management System</h1><p>1.html file not found!</p>";
        }
        
        return html;
    }

    string serveCSS() {
        string css = "HTTP/1.1 200 OK\r\n";
        css += "Content-Type: text/css\r\n\r\n";
        
        ifstream file("styles.css");
        if (file.is_open()) {
            string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
            css += content;
            file.close();
        } else {
            css += "/* CSS file not found */";
        }
        
        return css;
    }

    string serveJS() {
        string js = "HTTP/1.1 200 OK\r\n";
        js += "Content-Type: application/javascript\r\n\r\n";
        
        ifstream file("script.js");
        if (file.is_open()) {
            string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
            js += content;
            file.close();
        } else {
            js += "// JavaScript file not found";
        }
        
        return js;
    }

    map<string, string> parseJSON(const string& json) {
        map<string, string> result;
        string data = json;
        
        data.erase(remove_if(data.begin(), data.end(), ::isspace), data.end());
        
        size_t pos = 1;
        while (pos < data.length() - 1) {
            size_t keyStart = data.find('"', pos);
            if (keyStart == string::npos) break;
            
            size_t keyEnd = data.find('"', keyStart + 1);
            if (keyEnd == string::npos) break;
            
            string key = data.substr(keyStart + 1, keyEnd - keyStart - 1);
            
            size_t valueStart = data.find(':', keyEnd);
            if (valueStart == string::npos) break;
            
            size_t valueEnd = data.find(',', valueStart);
            if (valueEnd == string::npos) valueEnd = data.find('}', valueStart);
            if (valueEnd == string::npos) break;
            
            string value = data.substr(valueStart + 1, valueEnd - valueStart - 1);
            
            if (value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.length() - 2);
            }
            
            result[key] = value;
            pos = valueEnd + 1;
        }
        
        return result;
    }
};

int main() {
    srand(time(0));
    
    SimpleHTTPServer server(8080);
    
    if (!server.start()) {
        cerr << "Failed to start server" << endl;
        return 1;
    }
    
    server.run();
    
    return 0;
}
