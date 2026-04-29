#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <algorithm>
using namespace std;

// ================= HELPER =================
string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

// ================= ROOM BASE CLASS =================
class Room {
protected:
    int roomNumber;
    string type;
    double dailyRate;
    bool isBooked;
    string guestName;
    string contact;
    string checkInDate;
    string checkOutDate;

public:
    Room(int num, string t, double rate)
        : roomNumber(num), type(t), dailyRate(rate),
          isBooked(false), guestName("NA"), contact("NA"),
          checkInDate("NA"), checkOutDate("NA") {}

    virtual ~Room() {}

    virtual void checkIn(string name, string phone, string inDate, string outDate) {
        if (isBooked) {
            cout << "❌ Room already occupied!\n";
            return;
        }

        if (name.empty() || phone.empty()) {
            cout << "❌ Invalid guest details!\n";
            return;
        }

        if (outDate <= inDate) {
            cout << "❌ Invalid date range!\n";
            return;
        }

        guestName = name;
        contact = phone;
        checkInDate = inDate;
        checkOutDate = outDate;
        isBooked = true;

        cout << "✅ Check-in successful for " << guestName << endl;
    }

    int calculateDays() {
        int d1 = stoi(checkInDate.substr(8,2));
        int d2 = stoi(checkOutDate.substr(8,2));
        return d2 - d1;
    }

    virtual double calculateBill(int days) {
        return days * dailyRate;
    }

    virtual void checkOut() {
        if (!isBooked) {
            cout << "❌ Room already empty!\n";
            return;
        }

        int days = calculateDays();

        if (days <= 0) {
            cout << "❌ Invalid stay duration!\n";
            return;
        }

        double bill = calculateBill(days);

        cout << "\n----- BILL -----\n";
        cout << "Guest: " << guestName << endl;
        cout << "Stay: " << checkInDate << " to " << checkOutDate << endl;
        cout << "Days: " << days << endl;
        cout << "Total Bill: ₹" << fixed << setprecision(2) << bill << endl;

        isBooked = false;
        guestName = "NA";
        contact = "NA";
        checkInDate = "NA";
        checkOutDate = "NA";
    }

    void displayDetails() {
        cout << "Room No: " << roomNumber
             << " | Type: " << type
             << " | Rate: ₹" << dailyRate
             << " | Status: " << (isBooked ? "Booked" : "Available");

        if (isBooked) {
            cout << " | Guest: " << guestName
                 << " | From: " << checkInDate
                 << " | To: " << checkOutDate;
        }

        cout << endl;
    }

    int getRoomNumber() { return roomNumber; }
    string getGuestName() { return guestName; }

    // SAVE
    virtual void save(ofstream &out) {
        out << roomNumber << "|"
            << type << "|"
            << dailyRate << "|"
            << isBooked << "|"
            << guestName << "|"
            << contact << "|"
            << checkInDate << "|"
            << checkOutDate << '\n';
    }

    // LOAD
    virtual void load(string line) {
        stringstream ss(line);
        string temp;

        getline(ss, temp, '|'); roomNumber = stoi(temp);
        getline(ss, type, '|');
        getline(ss, temp, '|'); dailyRate = stod(temp);
        getline(ss, temp, '|'); isBooked = stoi(temp);
        getline(ss, guestName, '|');
        getline(ss, contact, '|');
        getline(ss, checkInDate, '|');
        getline(ss, checkOutDate, '|');
    }
};

// ================= LUXURY ROOM =================
class LuxuryRoom : public Room {
    double taxRate;

public:
    LuxuryRoom(int num, double rate)
        : Room(num, "Luxury", rate), taxRate(0.18) {}

    double calculateBill(int days) override {
        double base = days * dailyRate;
        return base + (base * taxRate);
    }
};

// ================= HOTEL SYSTEM =================
class HotelSystem {
    vector<Room*> rooms;
    string password = "admin";

public:
    ~HotelSystem() {
        saveData();
        for (auto r : rooms)
            delete r;
    }

    void initializeRooms() {
        rooms.push_back(new Room(101, "Standard", 1000));
        rooms.push_back(new Room(102, "Standard", 1000));
        rooms.push_back(new LuxuryRoom(201, 2000));
        rooms.push_back(new LuxuryRoom(202, 2000));
    }

    bool authenticate() {
        string pass;
        cout << "Enter Admin Password: ";
        cin >> pass;
        return pass == password;
    }

    void showRooms() {
        for (auto r : rooms)
            r->displayDetails();
    }

    Room* findRoom(int number) {
        for (auto r : rooms)
            if (r->getRoomNumber() == number)
                return r;
        return nullptr;
    }

    void checkIn() {
        int roomNo;
        string name, phone, inDate, outDate;

        cout << "Enter Room Number: ";
        cin >> roomNo;

        Room* room = findRoom(roomNo);
        if (!room) {
            cout << "❌ Room not found!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Guest Name: ";
        getline(cin, name);

        cout << "Enter Contact: ";
        getline(cin, phone);

        cout << "Enter Check-In Date (YYYY-MM-DD): ";
        getline(cin, inDate);

        cout << "Enter Check-Out Date (YYYY-MM-DD): ";
        getline(cin, outDate);

        room->checkIn(name, phone, inDate, outDate);
    }

    void checkOut() {
        int roomNo;

        cout << "Enter Room Number: ";
        cin >> roomNo;

        Room* room = findRoom(roomNo);
        if (!room) {
            cout << "❌ Room not found!\n";
            return;
        }

        room->checkOut();
    }

    void searchGuest() {
        string name;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Guest Name: ";
        getline(cin, name);

        string input = toLower(name);

        for (auto r : rooms) {
            if (toLower(r->getGuestName()) == input) {
                cout << "✅ Guest found in Room: " << r->getRoomNumber() << endl;
                return;
            }
        }

        cout << "❌ Guest not found.\n";
    }

    // FILE SAVE
    void saveData() {
        ofstream file("hotel_data.txt");
        for (auto r : rooms)
            r->save(file);
        file.close();
    }

    // FILE LOAD
    void loadData() {
        ifstream file("hotel_data.txt");
        if (!file) return;

        string line;
        int i = 0;

        while (getline(file, line) && i < rooms.size()) {
            if (!line.empty())
                rooms[i++]->load(line);
        }

        file.close();
    }

    void menu() {
        int choice;

        do {
            cout << "\n===== HOTEL MANAGEMENT =====\n";
            cout << "1. Show Rooms\n";
            cout << "2. Check-In\n";
            cout << "3. Check-Out\n";
            cout << "4. Search Guest\n";
            cout << "5. Save Data\n";
            cout << "6. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: showRooms(); break;
                case 2: checkIn(); break;
                case 3: checkOut(); break;
                case 4: searchGuest(); break;
                case 5: saveData(); cout << "✅ Saved!\n"; break;
                case 6: cout << "Exiting...\n"; break;
                default: cout << "❌ Invalid choice!\n";
            }

        } while (choice != 6);
    }
};

// ================= MAIN =================
int main() {
    HotelSystem hotel;

    if (!hotel.authenticate()) {
        cout << "❌ Access Denied!\n";
        return 0;
    }

    hotel.initializeRooms();
    hotel.loadData();
    hotel.menu();

    return 0;
}