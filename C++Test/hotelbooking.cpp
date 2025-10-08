#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Room {
private:
    int roomNumber;
    bool isBooked;
    string customerName;

public:
    Room(int number) {
        roomNumber = number;
        isBooked = false;
        customerName = "";
    }

    int getRoomNumber() const {
        return roomNumber;
    }

    bool getBookingStatus() const {
        return isBooked;
    }

    string getCustomerName() const {
        return customerName;
    }

    void display() const {
        cout << "Room " << roomNumber << ": ";
        if (isBooked)
            cout << "Booked by " << customerName << endl;
        else
            cout << "Available" << endl;
    }

    void book(string name) {
        if (isBooked) {
            cout << "Room " << roomNumber << " is already booked by " << customerName << ".\n";
        } else {
            isBooked = true;
            customerName = name;
            cout << "Room " << roomNumber << " successfully booked for " << customerName << ".\n";
        }
    }

    void cancelBooking() {
        if (isBooked) {
            cout << "Booking for " << customerName << " canceled.\n";
            isBooked = false;
            customerName = "";
        } else {
            cout << "Room " << roomNumber << " is not booked.\n";
        }
    }
};

class Hotel {
private:
    vector<Room> rooms;

public:
    Hotel() {
        // Initialize hotel with 5 rooms
        for (int i = 101; i <= 105; ++i) {
            rooms.push_back(Room(i));
        }
    }

    void displayRooms() const {
        cout << "\n--- Room List ---\n";
        for (const auto& room : rooms) {
            room.display();
        }
    }

    void bookRoom() {
        int roomNo;
        string name;
        cout << "Enter room number to book: ";
        cin >> roomNo;
        cin.ignore();  // Clear buffer
        cout << "Enter customer name: ";
        getline(cin, name);

        for (auto& room : rooms) {
            if (room.getRoomNumber() == roomNo) {
                room.book(name);
                return;
            }
        }
        cout << "Room number not found.\n";
    }

    void cancelRoomBooking() {
        int roomNo;
        cout << "Enter room number to cancel booking: ";
        cin >> roomNo;

        for (auto& room : rooms) {
            if (room.getRoomNumber() == roomNo) {
                room.cancelBooking();
                return;
            }
        }
        cout << "Room number not found.\n";
    }
};

int main() {
    Hotel hotel;
    int choice;

    do {
        cout << "\n=== Hotel Booking System (OOP) ===\n";
        cout << "1. Display Rooms\n";
        cout << "2. Book Room\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: hotel.displayRooms(); break;
            case 2: hotel.bookRoom(); break;
            case 3: hotel.cancelRoomBooking(); break;
            case 4: cout << "Thank you for using Hotel Booking System.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
