#include <iostream>
using namespace std;

struct Car {
    int id;
    char model[20];
    bool available;
};

int main() {
    Car cars[3] = {
        {1, "Toyota Camry", true},
        {2, "Honda Civic", true},
        {3, "Ford Mustang", true}
    };

    int choice, carId;

    while(true) {
        cout << "\nCar Rental System\n";
        cout << "1. Show Available Cars\n";
        cout << "2. Rent a Car\n";
        cout << "3. Return a Car\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "\nAvailable Cars:\n";
                for(int i = 0; i < 3; i++) {
                    if(cars[i].available) {
                        cout << "ID: " << cars[i].id 
                             << ", Model: " << cars[i].model << endl;
                    }
                }
                break;

            case 2:
                cout << "Enter car ID to rent: ";
                cin >> carId;
                if(carId >= 1 && carId <= 3) {
                    if(cars[carId-1].available) {
                        cars[carId-1].available = false;
                        cout << "You've rented " << cars[carId-1].model << endl;
                    } else {
                        cout << "Car already rented!\n";
                    }
                } else {
                    cout << "Invalid car ID!\n";
                }
                break;

            case 3:
                cout << "Enter car ID to return: ";
                cin >> carId;
                if(carId >= 1 && carId <= 3) {
                    if(!cars[carId-1].available) {
                        cars[carId-1].available = true;
                        cout << "Thank you for returning " << cars[carId-1].model << endl;
                    } else {
                        cout << "This car wasn't rented!\n";
                    }
                } else {
                    cout << "Invalid car ID!\n";
                }
                break;

            case 4:
                cout << "Thank you for using our system!";
                return 0;

            default:
                cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}