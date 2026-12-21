#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

// ================= MODELS =================
class Seat {
public:
    int number;
    bool booked;

    Seat(int n = 0, bool b = false) : number(n), booked(b) {}
};

class Passenger {
public:
    string pnr, name, gender;
    int age, trainNo, seatNo;

    void display() {
        cout << "\nPNR: " << pnr
             << "\nName: " << name
             << "\nAge: " << age
             << "\nGender: " << gender
             << "\nTrain No: " << trainNo
             << "\nSeat No: " << seatNo << endl;
    }
};

// ================= AUTH =================
class Auth {
private:
    string adminUser = "admin";
    string adminPass = "1234";

public:
    bool login() {
        string u, p;
        cout << "Username: "; cin >> u;
        cout << "Password: "; cin >> p;

        if (u == adminUser && p == adminPass) {
            cout << "Login successful!\n";
            return true;
        } else {
            cout << "Invalid credentials!\n";
            return false;
        }
    }
};

// ================= FILE MANAGER =================
class FileManager {
public:
    void saveTrain(int trainNo, string src, string dest, string date, int seats, int fare) {
        ofstream file("trains.txt", ios::app);
        file << trainNo << "," << src << "," << dest << ","
             << date << "," << seats << "," << fare << endl;

        ofstream sf("seats_" + to_string(trainNo) + ".txt");
        for (int i = 1; i <= seats; i++) {
            sf << i << ",0\n";
        }
    }

    void viewTrains() {
        ifstream file("trains.txt");
        string line;
        while (getline(file, line)) {
            cout << line << endl;
        }
    }

    vector<Seat> loadSeats(int trainNo) {
        vector<Seat> seats;
        ifstream file("seats_" + to_string(trainNo) + ".txt");

        int n, s;
        char c;

        while (file >> n >> c >> s) {
            seats.push_back(Seat(n, s));
        }
        return seats;
    }

    void saveSeats(int trainNo, vector<Seat>& seats) {
        ofstream file("seats_" + to_string(trainNo) + ".txt");
        for (auto &s : seats) {
            file << s.number << "," << s.booked << endl;
        }
    }

    void savePassenger(Passenger &p) {
        ofstream file("passengers.txt", ios::app);
        file << p.pnr << "," << p.name << "," << p.age << ","
             << p.gender << "," << p.trainNo << "," << p.seatNo << endl;
    }
};

// ================= MAIN SYSTEM =================
class TrainSystem {
private:
    FileManager fm;

    string generatePNR() {
        return "PNR" + to_string(rand() % 1000000);
    }

public:
    void addTrain() {
        int no, seats, fare;
        string src, dest, date;

        cout << "Train No: "; cin >> no;
        cout << "Source: "; cin >> src;
        cout << "Destination: "; cin >> dest;
        cout << "Date: "; cin >> date;
        cout << "Seats: "; cin >> seats;
        cout << "Fare: "; cin >> fare;

        fm.saveTrain(no, src, dest, date, seats, fare);
        cout << "Train added!\n";
    }

    void viewTrains() {
        fm.viewTrains();
    }

    void checkSeats() {
        int t;
        cout << "Train No: "; cin >> t;

        auto seats = fm.loadSeats(t);

        for (auto &s : seats) {
            cout << "Seat " << s.number << " : "
                 << (s.booked ? "Booked" : "Available") << endl;
        }
    }

    void bookTicket() {
        int t, seatNo;
        cout << "Train No: "; cin >> t;

        auto seats = fm.loadSeats(t);

        for (auto &s : seats) {
            cout << s.number << ":" << (s.booked ? "X " : "O ");
        }
        cout << endl;

        cout << "Seat No: ";
        cin >> seatNo;

        if (seatNo < 1 || seatNo > seats.size() || seats[seatNo - 1].booked) {
            cout << "Invalid seat!\n";
            return;
        }

        Passenger p;
        cout << "Name: "; cin >> p.name;
        cout << "Age: "; cin >> p.age;
        cout << "Gender: "; cin >> p.gender;

        p.trainNo = t;
        p.seatNo = seatNo;
        p.pnr = generatePNR();

        seats[seatNo - 1].booked = true;
        fm.saveSeats(t, seats);
        fm.savePassenger(p);

        cout << "Booked! PNR: " << p.pnr << endl;
    }

    void cancelTicket() {
        string pnr;
        cout << "PNR: ";
        cin >> pnr;

        ifstream file("passengers.txt");
        vector<string> records;
        string line;
        int t = 0, s = 0;
        bool found = false;

        while (getline(file, line)) {
            if (line.find(pnr) != string::npos) {
                found = true;
                stringstream ss(line);
                string temp;

                getline(ss, temp, ',');
                getline(ss, temp, ',');
                getline(ss, temp, ',');
                getline(ss, temp, ',');
                getline(ss, temp, ','); t = stoi(temp);
                getline(ss, temp, ','); s = stoi(temp);
            } else {
                records.push_back(line);
            }
        }

        if (!found) {
            cout << "Not found!\n";
            return;
        }

        ofstream out("passengers.txt");
        for (auto &r : records) out << r << endl;

        auto seats = fm.loadSeats(t);
        seats[s - 1].booked = false;
        fm.saveSeats(t, seats);

        cout << "Cancelled!\n";
    }

    void viewBooking() {
        string pnr;
        cout << "PNR: ";
        cin >> pnr;

        ifstream file("passengers.txt");
        string line;

        while (getline(file, line)) {
            if (line.find(pnr) != string::npos) {
                cout << line << endl;
                return;
            }
        }
        cout << "Not found!\n";
    }
};

// ================= MAIN =================
int main() {
    srand(time(0));

    TrainSystem system;
    Auth auth;

    int choice;

    while (true) {
        cout << "\n===== TRAIN SYSTEM =====\n";
        cout << "1. Admin\n2. User\n3. Exit\n";
        cin >> choice;

        if (choice == 1) {
            if (!auth.login()) continue;

            int ch;
            cout << "\n1. Add Train\n2. View Trains\n";
            cin >> ch;

            if (ch == 1) system.addTrain();
            else system.viewTrains();
        }
        else if (choice == 2) {
            int ch;
            cout << "\n1. View Trains\n2. Check Seats\n3. Book\n4. Cancel\n5. View Booking\n";
            cin >> ch;

            if (ch == 1) system.viewTrains();
            else if (ch == 2) system.checkSeats();
            else if (ch == 3) system.bookTicket();
            else if (ch == 4) system.cancelTicket();
            else if (ch == 5) system.viewBooking();
        }
        else break;
    }
}
