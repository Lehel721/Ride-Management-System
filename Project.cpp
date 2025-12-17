#include <iostream>
#include "System.h" 

using namespace std;

int main() {
    initQueue(&normalQ);
    initPQ(&premiumQ);
    initDrivers();
    for (int i = 0; i < MAX_ONGOING; i++)
        ongoing[i].active = 0;

    int choice;
    char name[30], type[10];

    while (1) {
        cout << endl << "Ride Sharing Simulation" << endl;
        cout << "1. Add Ride Request\n2. Display Status\n3. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            cout << "Enter Rider Name: ";
            cin >> name;
            cout << "Enter Type (Normal/Premium): ";
            cin >> type;

            for (int i = 0; type[i]; i++) {
                if (type[i] >= 'a' && type[i] <= 'z')
                    type[i] = type[i] - 32;
            }

            if (strcmp(type, "NORMAL") != 0 && strcmp(type, "PREMIUM") != 0) {
                cout << "Invalid type! Enter 'Normal' or 'Premium'." << endl;
                break;
            }

            Rider r;
            copyString(r.name, name);

            if (strcmp(type, "PREMIUM") == 0) {
                if (!isValidPremiumUser(name)) {
                    cout << "Access Denied: " << name << " is not a registered Premium user." << endl;
                    break;
                }
                copyString(r.type, (char*)"Premium");
                enqueuePQ(&premiumQ, r);
            } else {
                copyString(r.type, (char*)"Normal");
                enqueue(&normalQ, r);
            }
            
            cout << "Ride Added Successfully." << endl;
            break;
        }

        case 2:
            assignRide();
            updateRides();
            displayQueue(&normalQ, "Normal Queue");
            displayPQ(&premiumQ);
            displayQueue(&driverQ, "Available Drivers");
            displayOngoing();
            displayHistory();
            break;

        case 3:
            exit(0);

        default:
            cout << "Invalid choice. Try again." << endl;
        }

        sleep(2);
        updateRides();
        assignRide();
    }

    return 0;
}