#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <iomanip>
#include "httplib.h"
#include "json.hpp"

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
    // Modified bookRoom to accept JSON data and return JSON response
    json bookRoom(const json& bookingData) {
        try {
            Reservation res;
            res.reservationID = generateReservationID();

            res.fullName = bookingData["fullName"];
            res.contactNumber = bookingData["contactNumber"];
            res.emailAddress = bookingData["emailAddress"];
            res.idProof = bookingData["idProof"];
            res.checkInDate = bookingData["checkInDate"];
            res.checkInTime = bookingData["checkInTime"];
            res.checkOutDate = bookingData["checkOutDate"];
            res.checkOutTime = bookingData["checkOutTime"];
            res.numberOfNights = bookingData["numberOfNights"];
            res.adults = bookingData["adults"];
            res.children = bookingData["children"];
            res.roomType = bookingData["roomType"];
            res.paymentMethod = bookingData["paymentMethod"];
            res.advanceDeposit = bookingData.value("advanceDeposit", 0);
            res.billingAddress = bookingData.value("billingAddress", "");
            res.earlyCheckIn = bookingData.value("earlyCheckIn", false);
            res.lateCheckOut = bookingData.value("lateCheckOut", false);
            res.accessibilityRequirements = bookingData.value("accessibilityRequirements", false);
            res.extraBed = bookingData.value("extraBed", false);
            res.babyCot = bookingData.value("babyCot", false);
            res.mealPreference = bookingData.value("mealPreference", "Veg");

            res.totalAmount = calculateAmount(res.roomType, res.numberOfNights);
            res.roomNumber = generateRoomNumber();
            res.isBooked = true;
            
            reservations.push_back(res);
            totalRevenue += res.totalAmount;

            json response;
            response["success"] = true;
            response["message"] = "Room booked successfully";
            response["reservationID"] = res.reservationID;
            response["roomNumber"] = res.roomNumber;
            response["totalAmount"] = res.totalAmount;
            response["advanceDeposit"] = res.advanceDeposit;
            response["remainingBalance"] = res.totalAmount - res.advanceDeposit;

            return response;
        } catch (const exception& e) {
            json response;
            response["success"] = false;
            response["message"] = "Error booking room: " + string(e.what());
            return response;
        }
    }

    json viewReservations() {
        json response;
        response["success"] = true;
        response["reservations"] = json::array();

        for (const auto& res : reservations) {
            json reservation;
            reservation["reservationID"] = res.reservationID;
            reservation["fullName"] = res.fullName;
            reservation["contactNumber"] = res.contactNumber;
            reservation["emailAddress"] = res.emailAddress;
            reservation["idProof"] = res.idProof;
            reservation["checkInDate"] = res.checkInDate;
            reservation["checkInTime"] = res.checkInTime;
            reservation["checkOutDate"] = res.checkOutDate;
            reservation["checkOutTime"] = res.checkOutTime;
            reservation["numberOfNights"] = res.numberOfNights;
            reservation["adults"] = res.adults;
            reservation["children"] = res.children;
            reservation["roomType"] = res.roomType;
            reservation["roomNumber"] = res.roomNumber;
            reservation["paymentMethod"] = res.paymentMethod;
            reservation["advanceDeposit"] = res.advanceDeposit;
            reservation["billingAddress"] = res.billingAddress;
            reservation["earlyCheckIn"] = res.earlyCheckIn;
            reservation["lateCheckOut"] = res.lateCheckOut;
            reservation["accessibilityRequirements"] = res.accessibilityRequirements;
            reservation["extraBed"] = res.extraBed;
            reservation["babyCot"] = res.babyCot;
            reservation["mealPreference"] = res.mealPreference;
            reservation["totalAmount"] = res.totalAmount;
            reservation["isBooked"] = res.isBooked;

            response["reservations"].push_back(reservation);
        }

        return response;
    }

    json cancelReservation(int reservationID) {
        for (auto& res : reservations) {
            if (res.reservationID == reservationID) {
                if (!res.isBooked) {
                    json response;
                    response["success"] = false;
                    response["message"] = "Reservation already cancelled";
                    return response;
                }
                res.isBooked = false;
                totalRevenue -= res.totalAmount;
                
                json response;
                response["success"] = true;
                response["message"] = "Reservation cancelled successfully";
                response["refundAmount"] = res.totalAmount - res.advanceDeposit;
                return response;
            }
        }

        json response;
        response["success"] = false;
        response["message"] = "Reservation ID not found";
        return response;
    }

    json checkRoomAvailability() {
        int availableRooms = 50;
        for (const auto& res : reservations) {
            if (res.isBooked) {
                availableRooms--;
            }
        }

        json response;
        response["success"] = true;
        response["availableRooms"] = availableRooms;
        response["totalRooms"] = 50;
        response["occupiedRooms"] = 50 - availableRooms;
        return response;
    }

    json viewRevenue() {
        json response;
        response["success"] = true;
        response["totalRevenue"] = totalRevenue;
        response["activeReservations"] = 0;
        
        for (const auto& res : reservations) {
            if (res.isBooked) {
                response["activeReservations"] = response["activeReservations"].get<int>() + 1;
            }
        }
        
        return response;
    }
};

int main() {
    srand(time(0));
    HotelManagement hotel;
    httplib::Server server;

    // Enable CORS
    server.set_pre_routing_handler([](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
        
        if (req.method == "OPTIONS") {
            res.status = 200;
            return httplib::Server::HandlerResponse::Handled;
        }
        return httplib::Server::HandlerResponse::Unhandled;
    });

    // POST /book - Book a room
    server.Post("/book", [&hotel](const httplib::Request& req, httplib::Response& res) {
        try {
            json bookingData = json::parse(req.body);
            json response = hotel.bookRoom(bookingData);
            res.set_content(response.dump(), "application/json");
        } catch (const exception& e) {
            json errorResponse;
            errorResponse["success"] = false;
            errorResponse["message"] = "Invalid JSON data: " + string(e.what());
            res.status = 400;
            res.set_content(errorResponse.dump(), "application/json");
        }
    });

    // POST /cancel - Cancel a reservation
    server.Post("/cancel", [&hotel](const httplib::Request& req, httplib::Response& res) {
        try {
            json cancelData = json::parse(req.body);
            int reservationID = cancelData["reservationID"];
            json response = hotel.cancelReservation(reservationID);
            res.set_content(response.dump(), "application/json");
        } catch (const exception& e) {
            json errorResponse;
            errorResponse["success"] = false;
            errorResponse["message"] = "Invalid JSON data: " + string(e.what());
            res.status = 400;
            res.set_content(errorResponse.dump(), "application/json");
        }
    });

    // GET /reservations - View all reservations
    server.Get("/reservations", [&hotel](const httplib::Request& req, httplib::Response& res) {
        json response = hotel.viewReservations();
        res.set_content(response.dump(), "application/json");
    });

    // GET /availability - Check room availability
    server.Get("/availability", [&hotel](const httplib::Request& req, httplib::Response& res) {
        json response = hotel.checkRoomAvailability();
        res.set_content(response.dump(), "application/json");
    });

    // GET /revenue - View total revenue
    server.Get("/revenue", [&hotel](const httplib::Request& req, httplib::Response& res) {
        json response = hotel.viewRevenue();
        res.set_content(response.dump(), "application/json");
    });

    // Serve static files (HTML, CSS, JS)
    server.set_mount_point("/", "./");

    cout << "Hotel Management API Server starting on http://localhost:8080" << endl;
    cout << "Available endpoints:" << endl;
    cout << "  POST /book - Book a room" << endl;
    cout << "  POST /cancel - Cancel a reservation" << endl;
    cout << "  GET /reservations - View all reservations" << endl;
    cout << "  GET /availability - Check room availability" << endl;
    cout << "  GET /revenue - View total revenue" << endl;
    cout << "  Static files served from current directory" << endl;

    server.listen("localhost", 8080);
    return 0;
}
