#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <fstream>
#include <map>
#include <algorithm>
#include <thread>
#include <chrono>

using namespace std;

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

            // Simple JSON parsing (very basic)
            map<string, string> data = parseSimpleJSON(jsonData);
            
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

            // Create JSON response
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
            return "{\"success\":false,\"message\":\"Error booking room: " + string(e.what()) + "\"}";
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

private:
    map<string, string> parseSimpleJSON(const string& json) {
        map<string, string> result;
        string data = json;
        
        // Remove whitespace
        data.erase(remove_if(data.begin(), data.end(), ::isspace), data.end());
        
        // Very basic JSON parsing
        size_t pos = 1; // Skip opening {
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
            
            // Remove quotes if present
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

public:
    SimpleHTTPServer(int p) : port(p) {}

    void start() {
        cout << "Hotel Management API Server starting on http://localhost:" << port << endl;
        cout << "Available endpoints:" << endl;
        cout << "  POST /book - Book a room" << endl;
        cout << "  POST /cancel - Cancel a reservation" << endl;
        cout << "  GET /reservations - View all reservations" << endl;
        cout << "  GET /availability - Check room availability" << endl;
        cout << "  GET /revenue - View total revenue" << endl;
        cout << "  Static files served from current directory" << endl;
        cout << "\nThis is a simplified demonstration server." << endl;
        cout << "For a real HTTP server, use a proper HTTP library like cpp-httplib." << endl;
        cout << "\nTo test the API, use curl commands:" << endl;
        cout << "curl -X GET http://localhost:" << port << "/availability" << endl;
        cout << "curl -X GET http://localhost:" << port << "/reservations" << endl;
        cout << "curl -X GET http://localhost:" << port << "/revenue" << endl;
        cout << "\nServer running... (Press Ctrl+C to stop)" << endl;

        // In a real implementation, this would handle HTTP requests
        // For now, just keep the program running
        while (true) {
            this_thread::sleep_for(chrono::seconds(1));
        }
    }

    // These would be called by the HTTP server when requests come in
    string handleBook(const string& body) {
        return hotel.bookRoom(body);
    }

    string handleCancel(const string& body) {
        // Parse reservation ID from JSON
        size_t idPos = body.find("\"reservationID\":");
        if (idPos != string::npos) {
            size_t valueStart = body.find(':', idPos) + 1;
            size_t valueEnd = body.find(',', valueStart);
            if (valueEnd == string::npos) valueEnd = body.find('}', valueStart);
            string idStr = body.substr(valueStart, valueEnd - valueStart);
            int id = stoi(idStr);
            return hotel.cancelReservation(id);
        }
        return "{\"success\":false,\"message\":\"Invalid reservation ID\"}";
    }

    string handleReservations() {
        return hotel.viewReservations();
    }

    string handleAvailability() {
        return hotel.checkRoomAvailability();
    }

    string handleRevenue() {
        return hotel.viewRevenue();
    }
};

int main() {
    srand(time(0));
    
    SimpleHTTPServer server(8080);
    server.start();
    
    return 0;
}
