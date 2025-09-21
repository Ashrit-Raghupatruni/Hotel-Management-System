#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <map>
#include <algorithm>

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

            // Parse JSON data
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

    // Test function to add sample data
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

int main() {
    srand(time(0));
    HotelManagement hotel;
    
    // Add some sample data for testing
    hotel.addSampleData();
    
    cout << "=== Hotel Management System - API Testing ===" << endl;
    cout << "This program demonstrates the hotel management functions." << endl;
    cout << "For a real web server, you would need to integrate with an HTTP library." << endl;
    cout << endl;
    
    // Test the functions
    cout << "1. Checking room availability:" << endl;
    cout << hotel.checkRoomAvailability() << endl << endl;
    
    cout << "2. Viewing reservations:" << endl;
    cout << hotel.viewReservations() << endl << endl;
    
    cout << "3. Viewing revenue:" << endl;
    cout << hotel.viewRevenue() << endl << endl;
    
    cout << "4. Testing booking (sample data):" << endl;
    string sampleBooking = "{"
        "\"fullName\":\"Jane Smith\","
        "\"contactNumber\":\"9876543210\","
        "\"emailAddress\":\"jane@example.com\","
        "\"idProof\":\"B8765432\","
        "\"checkInDate\":\"2024-02-01\","
        "\"checkInTime\":\"15:00\","
        "\"checkOutDate\":\"2024-02-03\","
        "\"checkOutTime\":\"11:00\","
        "\"numberOfNights\":2,"
        "\"adults\":1,"
        "\"children\":0,"
        "\"roomType\":\"Single\","
        "\"paymentMethod\":\"Credit/Debit Card\","
        "\"advanceDeposit\":50,"
        "\"billingAddress\":\"123 Main St\","
        "\"earlyCheckIn\":false,"
        "\"lateCheckOut\":false,"
        "\"accessibilityRequirements\":false,"
        "\"extraBed\":false,"
        "\"babyCot\":false,"
        "\"mealPreference\":\"Veg\""
    "}";
    cout << hotel.bookRoom(sampleBooking) << endl << endl;
    
    cout << "5. Checking availability after booking:" << endl;
    cout << hotel.checkRoomAvailability() << endl << endl;
    
    cout << "6. Testing cancellation:" << endl;
    cout << hotel.cancelReservation(1234) << endl << endl;
    
    cout << "=== Integration Instructions ===" << endl;
    cout << "To integrate with a web server:" << endl;
    cout << "1. Use a library like cpp-httplib, Pistache, or cpprest" << endl;
    cout << "2. Create HTTP endpoints that call these functions" << endl;
    cout << "3. Handle JSON parsing and response formatting" << endl;
    cout << "4. Serve static files for the frontend" << endl;
    cout << endl;
    cout << "Example curl commands for testing:" << endl;
    cout << "curl -X GET http://localhost:8080/availability" << endl;
    cout << "curl -X GET http://localhost:8080/reservations" << endl;
    cout << "curl -X POST http://localhost:8080/book -H 'Content-Type: application/json' -d '...'" << endl;
    
    return 0;
}
