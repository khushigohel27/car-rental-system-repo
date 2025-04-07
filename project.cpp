#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>  // for controlling output formatting

using namespace std;

// Car class to manage car details
class Car {
public:
    string carName;
    string carModel;
    int rentPerDay;
    bool isRented;

    Car(string name, string model, int rent) {
        carName = name;
        carModel = model;
        rentPerDay = rent;
        isRented = false;
    }

    void rentCar() {
        isRented = true;
    }

    void returnCar() {
        isRented = false;
    }

    int getRentalCost(int days) {
        return rentPerDay * days;
    }
};

// Customer class to manage customer details
class Customer {
public:
    string name;
    string email;
    vector<pair<string, int>> rentedCars;  // Pair of car model and rental duration

    Customer() : name(""), email("") {}  // Default constructor for map usage

    Customer(string customerName, string customerEmail) {
        name = customerName;
        email = customerEmail;
    }

    void rentCar(string carModel, int days) {
        rentedCars.push_back({carModel, days});
    }

    void returnCar() {
        rentedCars.clear();  // Reset rented cars when customer returns all
    }

    void displayRentalHistory() {
        if (rentedCars.empty()) {
            cout << "No rental history." << endl;
        } else {
            cout << "Rental History for " << name << " (" << email << "):\n";
            for (auto &rental : rentedCars) {
                cout << "Car: " << rental.first << " | Duration: " << rental.second << " days\n";
            }
        }
    }
};

class CarRentalSystem {
private:
    vector<Car> cars;
    map<int, Customer> customers; // Customer ID -> Customer

public:
    CarRentalSystem() {
        // Adding some cars to the system
        cars.push_back(Car("Toyota Corolla", "2020", 50));
        cars.push_back(Car("Honda Civic", "2022", 60));
        cars.push_back(Car("Ford Mustang", "2021", 100));
        cars.push_back(Car("Chevrolet Malibu", "2023", 80));
    }

    // Show all cars available for rent
    void showAvailableCars() {
        cout << "\nAvailable Cars for Rent:\n";
        bool available = false;
        for (int i = 0; i < cars.size(); i++) {
            if (!cars[i].isRented) {
                available = true;
                cout << i + 1 << ". " << cars[i].carName << " (" << cars[i].carModel << ") - Rent per day: $" << cars[i].rentPerDay << endl;
            }
        }
        if (!available) {
            cout << "No cars available at the moment.\n";
        }
    }

    // Rent a car to a customer
    void rentCar(int carIndex, Customer &customer, int days) {
        if (carIndex < 1 || carIndex > cars.size()) {
            cout << "Invalid car selection.\n";
            return;
        }
        Car &selectedCar = cars[carIndex - 1];
        if (selectedCar.isRented) {
            cout << "Sorry, the car is already rented.\n";
        } else {
            selectedCar.rentCar();
            customer.rentCar(selectedCar.carModel, days);
            cout << selectedCar.carName << " (" << selectedCar.carModel << ") rented for " << days << " days.\n";
        }
    }

    // Return a car and calculate the bill with tax and discount
    void returnCar(int carIndex, Customer &customer) {
        if (carIndex < 1 || carIndex > cars.size()) {
            cout << "Invalid car selection.\n";
            return;
        }
        Car &selectedCar = cars[carIndex - 1];
        if (!selectedCar.isRented) {
            cout << "This car is not rented.\n";
            return;
        }

        // Calculate total bill
        int totalAmount = 0;
        for (auto &rental : customer.rentedCars) {
            if (rental.first == selectedCar.carModel) {
                totalAmount = selectedCar.getRentalCost(rental.second);
                break;
            }
        }

        // Apply discount (10% discount for rentals longer than 7 days)
        double discount = (totalAmount > 7 * selectedCar.rentPerDay) ? 0.10 : 0.0;
        totalAmount -= (totalAmount * discount);

        // Apply tax (8% sales tax)
        double tax = totalAmount * 0.08;
        totalAmount += tax;

        // Final bill with discount and tax
        cout << "\nReturning " << selectedCar.carName << " (" << selectedCar.carModel << ")\n";
        cout << "Original cost: $" << totalAmount / (1 + 0.08) << endl;
        cout << "Discount applied: " << discount * 100 << "%\n";
        cout << "Tax applied: $" << tax << endl;
        cout << "Total bill: $" << fixed << setprecision(2) << totalAmount << endl;

        selectedCar.returnCar();
        customer.rentedCars.clear();  // Clear rented cars once returned
    }

   // Add new customer
    void addCustomer(int customerId, string name, string email) {
        customers[customerId] = Customer(name, email);
    }

    // Display customer's rental history
    void displayCustomerHistory(int customerId) {
        if (customers.find(customerId) != customers.end()) {
            customers[customerId].displayRentalHistory();
        } else {
            cout << "Customer not found.\n";
        }
    }

    // Accessor method to retrieve customer by ID
    Customer& getCustomerById(int customerId) {
        return customers[customerId];
    }
};

int main() {
    CarRentalSystem system;
    int choice, carChoice, customerId, days;

    // Add a few customers for demonstration
    system.addCustomer(1, "John Doe", "johndoe@example.com");
    system.addCustomer(2, "Jane Smith", "janesmith@example.com");

    do {
        cout << "\n--- Car Rental System ---\n";
        cout << "1. Show available cars\n";
        cout << "2. Rent a car\n";
        cout << "3. Return a car\n";
        cout << "4. Show customer rental history\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.showAvailableCars();
                break;
            case 2:
                cout << "Enter Customer ID (1 or 2): ";
                cin >> customerId;
                if (system.getCustomerById(customerId).name == "") {
                    cout << "Customer not found.\n";
                    break;
                }
                system.showAvailableCars();
                cout << "Select the car number to rent: ";
                cin >> carChoice;
                cout << "Enter number of days to rent: ";
                cin >> days;
                system.rentCar(carChoice, system.getCustomerById(customerId), days);
                break;
            case 3:
                cout << "Enter Customer ID (1 or 2): ";
                cin >> customerId;
                if (system.getCustomerById(customerId).name == "") {
                    cout << "Customer not found.\n";
                    break;
                }
                system.showAvailableCars();
                cout << "Select the car number to return: ";
                cin >> carChoice;
                system.returnCar(carChoice, system.getCustomerById(customerId));
                break;
            case 4:
                cout << "Enter Customer ID (1 or 2): ";
                cin >> customerId;
                system.displayCustomerHistory(customerId);
                break;
            case 5:
                cout << "Thank you for using the car rental system!" << endl;
                break;
            default:
                cout << "Invalid choice, please try again.\n";
        }
    } while (choice != 5);

    return 0;
}
