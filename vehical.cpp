#include <iostream>
#include <string>
using namespace std;

/* ================= BASE CLASS ================= */
class Vehicle {
protected:
    int vehicleID;
    string manufacturer;
    string model;
    int year;

public:
    static int totalVehicles;

    Vehicle() {
        vehicleID = 0;
        manufacturer = "";
        model = "";
        year = 0;
        totalVehicles++;
    }

    Vehicle(int id, string manu, string mod, int y) {
        vehicleID = id;
        manufacturer = manu;
        model = mod;
        year = y;
        totalVehicles++;
    }

    virtual ~Vehicle() {
        totalVehicles--;
    }

    // Getters & Setters
    int getVehicleID() { return vehicleID; }
    void setVehicleID(int id) { vehicleID = id; }

    string getManufacturer() { return manufacturer; }
    void setManufacturer(string m) { manufacturer = m; }

    string getModel() { return model; }
    void setModel(string m) { model = m; }

    int getYear() { return year; }
    void setYear(int y) { year = y; }

    virtual void display() {
        cout << "ID: " << vehicleID
             << "\nManufacturer: " << manufacturer
             << "\nModel: " << model
             << "\nYear: " << year << endl;
    }
};

int Vehicle::totalVehicles = 0;

/* ================= SINGLE INHERITANCE ================= */
class Car : public Vehicle {
protected:
    string fuelType;

public:
    Car() : Vehicle() {
        fuelType = "";
    }

    Car(int id, string manu, string mod, int y, string fuel)
        : Vehicle(id, manu, mod, y) {
        fuelType = fuel;
    }

    void display() override {
        Vehicle::display();
        cout << "Fuel Type: " << fuelType << endl;
    }
};

/* ================= MULTILEVEL INHERITANCE ================= */
class ElectricCar : public Car {
protected:
    int batteryCapacity;

public:
    ElectricCar(int id, string manu, string mod, int y, string fuel, int battery)
        : Car(id, manu, mod, y, fuel) {
        batteryCapacity = battery;
    }

    void display() override {
        Car::display();
        cout << "Battery Capacity: " << batteryCapacity << " kWh" << endl;
    }
};

/* ================= BASE FOR MULTIPLE INHERITANCE ================= */
class Aircraft {
protected:
    int flightRange;

public:
    Aircraft() {
        flightRange = 0;
    }

    Aircraft(int range) {
        flightRange = range;
    }

    void displayAircraft() {
        cout << "Flight Range: " << flightRange << " km" << endl;
    }
};

/* ================= MULTIPLE INHERITANCE ================= */
class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar(int id, string manu, string mod, int y, string fuel, int range)
        : Car(id, manu, mod, y, fuel), Aircraft(range) {}

    void display() {
        Car::display();
        Aircraft::displayAircraft();
    }
};

/* ================= MULTILEVEL ================= */
class SportsCar : public ElectricCar {
    int topSpeed;

public:
    SportsCar(int id, string manu, string mod, int y, string fuel,
              int battery, int speed)
        : ElectricCar(id, manu, mod, y, fuel, battery) {
        topSpeed = speed;
    }

    void display() override {
        ElectricCar::display();
        cout << "Top Speed: " << topSpeed << " km/h" << endl;
    }
};

/* ================= HIERARCHICAL ================= */
class Sedan : public Car {
public:
    Sedan(int id, string manu, string mod, int y, string fuel)
        : Car(id, manu, mod, y, fuel) {}

    void display() override {
        cout << "Sedan Car\n";
        Car::display();
    }
};

class SUV : public Car {
public:
    SUV(int id, string manu, string mod, int y, string fuel)
        : Car(id, manu, mod, y, fuel) {}

    void display() override {
        cout << "SUV Car\n";
        Car::display();
    }
};

/* ================= VEHICLE REGISTRY ================= */
class VehicleRegistry {
    Vehicle* vehicles[50];
    int count;

public:
    VehicleRegistry() {
        count = 0;
    }

    void addVehicle(Vehicle* v) {
        vehicles[count++] = v;
    }

    void displayAll() {
        for (int i = 0; i < count; i++) {
            cout << "\n----------------\n";
            vehicles[i]->display();
        }
    }

    void searchByID(int id) {
        for (int i = 0; i < count; i++) {
            if (vehicles[i]->getVehicleID() == id) {
                vehicles[i]->display();
                return;
            }
        }
        cout << "Vehicle not found!\n";
    }
};

/* ================= MAIN FUNCTION ================= */
int main() {
    VehicleRegistry registry;
    int choice;

    do {
        cout << "\n===== VEHICLE REGISTRY =====\n";
        cout << "1. Add Sedan\n";
        cout << "2. Add SUV\n";
        cout << "3. Add Electric Sports Car\n";
        cout << "4. Add Flying Car\n";
        cout << "5. View All Vehicles\n";
        cout << "6. Search Vehicle by ID\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            registry.addVehicle(new Sedan(1, "Honda", "City", 2022, "Petrol"));
        } 
        else if (choice == 2) {
            registry.addVehicle(new SUV(2, "Toyota", "Fortuner", 2023, "Diesel"));
        }
        else if (choice == 3) {
            registry.addVehicle(new SportsCar(3, "Tesla", "Roadster", 2024,
                                              "Electric", 100, 400));
        }
        else if (choice == 4) {
            registry.addVehicle(new FlyingCar(4, "Aero", "SkyCar", 2025,
                                              "Hybrid", 800));
        }
        else if (choice == 5) {
            registry.displayAll();
        }
        else if (choice == 6) {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            registry.searchByID(id);
        }

    } while (choice != 7);

    cout << "Total Vehicles: " << Vehicle::totalVehicles << endl;
    return 0;
}
