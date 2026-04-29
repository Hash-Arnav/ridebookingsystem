int main() {
    BookingSystem bs;

    bs.addDriver("Ravi", "Sedan", 10.5);
    bs.addDriver("Priya", "SUV", 15.0);

    int choice;
    while (true) {
        cout << "\n1. Book Ride\n2. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string name;
            float dist;
            cout << "Customer Name: ";
            getline(cin, name);
            cout << "Distance (km): ";
            cin >> dist;

            bs.bookRide(name, dist);
        } 
        else if (choice == 2) {
            break;
        }
    }
    return 0;
}