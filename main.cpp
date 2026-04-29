#include <iostream>
#include <vector>
#include <string>
using namespace std;
class Driver {
public:
    string name;
    string vehicleType;
    float ratePerKm; // Added rate
    bool isAvailable;

    Driver(string n, string vType, float rate) {
        name = n;
        vehicleType = vType;
        ratePerKm = rate;
        isAvailable = true;
    }

    void showDetails() {
        cout << "Driver: " << name << " | Vehicle: " << vehicleType 
             << " | Rate: $" << ratePerKm << "/km | Status: " << (isAvailable ? "Available" : "Busy") << endl;
    }
};

class Ride {
public:
    string customerName;
    Driver* assignedDriver;
    float distance;
    float totalFare;
    string status;

    Ride(string cName, Driver* dvr, float dist) {
        customerName = cName;
        assignedDriver = dvr;
        distance = dist;
        totalFare = dist * dvr->ratePerKm; // Calculate fare
        status = "Confirmed";
        assignedDriver->isAvailable = false;
    }

    void showRideInfo() {
        cout << "\n--- Ride Info ---" << endl;
        cout << "Customer: " << customerName << endl;
        cout << "Driver: " << assignedDriver->name << " (" << assignedDriver->vehicleType << ")" << endl;
        cout << "Distance: " << distance << " km" << endl;
        cout << "Total Fare: $" << totalFare << endl;
        cout << "Status: " << status << endl;
    }
};

class BookingSystem {
public:
    vector<Driver*> drivers;
    vector<Ride*> rides;

    void addDriver(string name, string type, float rate) {
        drivers.push_back(new Driver(name, type, rate));
    }

    void bookRide(string cName, float dist) {
        Driver* available = nullptr;
        for (auto d : drivers) {
            if (d->isAvailable) {
                available = d;
                break;
            }
        }

        if (!available) {
            cout << "No drivers available!" << endl;
            return;
        }

        Ride* newRide = new Ride(cName, available, dist);
        rides.push_back(newRide);
        newRide->showRideInfo();
    }

    void completeRide(string cName) {
        for (auto r : rides) {
            if (r->customerName == cName && r->status == "Confirmed") {
                r->status = "Completed";
                r->assignedDriver->isAvailable = true;
                cout << "Ride completed for " << cName << ". Bill: $" << r->totalFare << endl;
                return;
            }
        }
        cout << "Active ride not found." << endl;
    }

    ~BookingSystem() {
        for (auto r : rides) delete r;
        for (auto d : drivers) delete d;
    }
};

int main() {
    BookingSystem bs;
    // Pre-load drivers with different rates
    bs.addDriver("Ravi", "Sedan", 10.5);
    bs.addDriver("Priya", "SUV", 15.0);
    bs.addDriver("Arjun", "Auto", 7.0);

    int choice;
    while (true) {
        cout << "\n1. Book Ride\n2. Complete Ride\n3. View Drivers\n4. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string name;
            float dist;
            cout << "Customer Name: "; getline(cin, name);
            cout << "Distance (km): "; cin >> dist;
            bs.bookRide(name, dist);
        } else if (choice == 2) {
            string name;
            cout << "Enter Customer Name: "; getline(cin, name);
            bs.completeRide(name);
        } else if (choice == 3) {
            for (auto d : bs.drivers) d->showDetails();
        } else if (choice == 4) {
            break;
        }
    }
    return 0;
}