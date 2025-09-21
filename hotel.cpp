#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>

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

    bool getYesNoInput(const string& prompt) {
        string input;
        while (true) {
            cout << prompt << " (y/n): ";
            cin >> input;
            if (input == "y" || input == "Y") return true;
            else if (input == "n" || input == "N") return false;
            else cout << "Invalid input. Please enter 'y' or 'n'.\n";
        }
    }

public:
    void bookRoom() {
        Reservation res;
        res.reservationID = generateReservationID();

        cin.ignore();

        cout<<"Guest Information"<<endl;
        cout << "Enter full name: ";
        getline(cin, res.fullName);

        cout << "Enter contact number: ";
        getline(cin, res.contactNumber);

        cout << "Enter email address: ";
        getline(cin, res.emailAddress);

        cout << "Enter ID proof / Passport details: ";
        getline(cin, res.idProof);

        cout << "Enter check-in date (YYYY-MM-DD): ";
        getline(cin, res.checkInDate);

        cout << "Enter check-in time (HH:MM): ";
        getline(cin, res.checkInTime);

        cout << "Enter check-out date (YYYY-MM-DD): ";
        getline(cin, res.checkOutDate);

        cout << "Enter check-out time (HH:MM): ";
        getline(cin, res.checkOutTime);

        cout << "Enter number of nights: ";
        cin >> res.numberOfNights;

        cout << "Enter number of adults: ";
        cin >> res.adults;

        cout << "Enter number of children: ";
        cin >> res.children;
        cin.ignore();
        cout<<endl;

        cout << "Select room type preference:\n";
        cout << "1. Single\n2. Double\n3. Suite\n4. Deluxe\n";
        int roomChoice;
        while (true) {
            cout << "Enter choice (1-4): ";
            cin >> roomChoice;
            if (roomChoice >= 1 && roomChoice <= 4) break;
            cout << "Invalid choice. Please enter a number between 1 and 4.\n";
        }
        cin.ignore();

        switch (roomChoice) {
            case 1: res.roomType = "Single"; break;
            case 2: res.roomType = "Double"; break;
            case 3: res.roomType = "Suite"; break;
            case 4: res.roomType = "Deluxe"; break;
        }

        cout << "Select payment method:\n";
        cout << "1. Credit/Debit Card\n2. Online Wallet\n3. Cash at Hotel\n";
        int paymentChoice;
        while (true) {
            cout << "Enter choice (1-3): ";
            cin >> paymentChoice;
            if (paymentChoice >= 1 && paymentChoice <= 3) break;
            cout << "Invalid choice. Please enter a number between 1 and 3.\n";
        }
        cin.ignore();

        switch (paymentChoice) {
            case 1: res.paymentMethod = "Credit/Debit Card"; break;
            case 2: res.paymentMethod = "Online Wallet"; break;
            case 3: res.paymentMethod = "Cash at Hotel"; break;
        }

        cout << "Enter advance deposit amount (enter 0 if none): ";
        cin >> res.advanceDeposit;
        cin.ignore();

        cout << "Enter billing address (leave blank if not required): ";
        getline(cin, res.billingAddress);

        res.earlyCheckIn = getYesNoInput("Do you require early check-in?");
        res.lateCheckOut = getYesNoInput("Do you require late check-out?");
        res.accessibilityRequirements = getYesNoInput("Do you have any accessibility requirements?");
        res.extraBed = getYesNoInput("Do you require an extra bed?");
        res.babyCot = getYesNoInput("Do you require a baby cot?");

        cout << "Select meal preference:\n";
        cout << "1. Veg\n2. Non-Veg\n";
        int mealChoice;
        while (true) {
            cout << "Enter choice (1-2): ";
            cin >> mealChoice;
            if (mealChoice == 1 || mealChoice == 2) break;
            cout << "Invalid choice. Please enter 1 or 2.\n";
        }
        cin.ignore();

        res.mealPreference = (mealChoice == 1) ? "Veg" : "Non-Veg";

        res.totalAmount = calculateAmount(res.roomType, res.numberOfNights);

        res.roomNumber = generateRoomNumber();

        res.isBooked = true;
        reservations.push_back(res);
        totalRevenue += res.totalAmount;

        cout << "\nRoom booked successfully. Reservation ID: " << res.reservationID << endl;
        cout << "Total amount to be paid: $" << res.totalAmount << endl;
        if (res.advanceDeposit > 0) {
            cout << "Advance deposit paid: $" << res.advanceDeposit << endl;
            cout << "Remaining balance: $" << (res.totalAmount - res.advanceDeposit) << endl;
        }
        cout << "Your assigned room number is: " << res.roomNumber << endl;
        cout << "Thank you for visiting!\n";
    }

    void viewReservations() {
        if (reservations.empty()) {
            cout << "No reservations found.\n";
            return;
        }

        cout << "\n===== Reservations List =====\n";
        for (const auto& res : reservations) {
            cout << "Reservation ID: " << res.reservationID << "\n"
                 << "Guest Name: " << res.fullName << "\n"
                 << "Contact Number: " << res.contactNumber << "\n"
                 << "Email: " << res.emailAddress << "\n"
                 << "ID Proof: " << res.idProof << "\n"
                 << "Check-in: " << res.checkInDate << " " << res.checkInTime << "\n"
                 << "Check-out: " << res.checkOutDate << " " << res.checkOutTime << "\n"
                 << "Nights: " << res.numberOfNights << "\n"
                 << "Guests (Adults/Children): " << res.adults << "/" << res.children << "\n"
                 << "Room Type: " << res.roomType << "\n"
                 << "Room Number: " << res.roomNumber << "\n"
                 << "Payment Method: " << res.paymentMethod << "\n"
                 << "Advance Deposit: $" << res.advanceDeposit << "\n"
                 << "Billing Address: " << (res.billingAddress.empty() ? "N/A" : res.billingAddress) << "\n"
                 << "Special Requests:\n"
                 << "  Early Check-in: " << (res.earlyCheckIn ? "Yes" : "No") << "\n"
                 << "  Late Check-out: " << (res.lateCheckOut ? "Yes" : "No") << "\n"
                 << "  Accessibility Requirements: " << (res.accessibilityRequirements ? "Yes" : "No") << "\n"
                 << "  Extra Bed: " << (res.extraBed ? "Yes" : "No") << "\n"
                 << "  Baby Cot: " << (res.babyCot ? "Yes" : "No") << "\n"
                 << "  Meal Preference: " << res.mealPreference << "\n"
                 << "Total Amount: $" << res.totalAmount << "\n"
                 << "Status: " << (res.isBooked ? "Booked" : "Cancelled") << "\n"
                 << "-----------------------------\n";
        }
    }

    void cancelReservation() {
        int reservationID;
        cout << "Enter Reservation ID to cancel: ";
        cin >> reservationID;

        for (auto& res : reservations) {
            if (res.reservationID == reservationID) {
                if (!res.isBooked) {
                    cout << "Reservation already cancelled.\n";
                    return;
                }
                res.isBooked = false;
                totalRevenue -= res.totalAmount;
                cout << "Reservation cancelled successfully.\n";
                return;
            }
        }

        cout << "Reservation ID not found.\n";
    }

    void checkRoomAvailability() {
        int availableRooms = 50;
        for (const auto& res : reservations) {
            if (res.isBooked) {
                availableRooms--;
            }
        }

        cout << "Currently, there are " << availableRooms << " rooms available.\n";
    }

    void viewRevenue() {
        cout << "Total Revenue: $" << totalRevenue << endl;
    }
};

int main() {
    srand(time(0));

    HotelManagement hotel;
    int choice;

    do {
        cout << "\n===== Hotel Management System =====\n";
        cout << "1. Book Room\n2. View Reservations\n3. Cancel Reservation\n4. Check Room Availability\n5. View Total Revenue\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                hotel.bookRoom();
                break;
            case 2:
                hotel.viewReservations();
                break;
            case 3:
                hotel.cancelReservation();
                break;
            case 4:
                hotel.checkRoomAvailability();
                break;
            case 5:
                hotel.viewRevenue();
                break;
            case 6:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);

    return 0;
}