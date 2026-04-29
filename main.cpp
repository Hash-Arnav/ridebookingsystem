int main() {
    BookingSystem bs;

    // Drivers added here
    bs.addDriver("Ravi", "Sedan", 10.5);
    bs.addDriver("Priya", "SUV", 15.0);
    bs.addDriver("Arjun", "Auto", 7.0);

    int choice;
    while (true) {
        cout << "\n1. View Drivers\n2. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            for (auto d : bs.drivers)
                d->showDetails();
        } 
        else if (choice == 2) {
            break;
        }
    }
    return 0;
}