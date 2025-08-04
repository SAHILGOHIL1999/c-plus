#include <iostream>
#include <string>
using namespace std;

// Base Vehicle Class
class Vehicle {
protected:
    string vehicleCode;
    string brand;
    string modelName;
    int manufactureYear;
    static int totalVehicleCount;

public:
    // Constructor
    Vehicle(string code = "", string b = "", string model = "", int year = 0) {
        vehicleCode = code;
        brand = b;
        modelName = model;
        manufactureYear = year;
        totalVehicleCount++;
    }

    // Destructor
    virtual ~Vehicle() {
        totalVehicleCount--;
    }

    // Getters
    string getVehicleCode() const { return vehicleCode; }
    string getBrand() const { return brand; }
    string getModelName() const { return modelName; }
    int getManufactureYear() const { return manufactureYear; }
    static int getTotalVehicleCount() { return totalVehicleCount; }

    // Setters
    void setVehicleCode(string code) { vehicleCode = code; }
    void setBrand(string b) { brand = b; }
    void setModelName(string model) { modelName = model; }
    void setManufactureYear(int year) { manufactureYear = year; }

    // Virtual display method
    virtual void showVehicleInfo() {
        cout << "Vehicle ID: " << vehicleCode << endl;
        cout << "Brand: " << brand << endl;
        cout << "Model: " << modelName << endl;
        cout << "Year: " << manufactureYear << endl;
    }
};

// Initialize static member
int Vehicle::totalVehicleCount = 0;

// Single Inheritance: Car inherits from Vehicle
class Car : public Vehicle {
protected:
    string fuelCategory;

public:
    Car(string code = "", string b = "", string model = "", int year = 0, string fuel = "") 
        : Vehicle(code, b, model, year) {
        fuelCategory = fuel;
    }

    string getFuelCategory() const { return fuelCategory; }
    void setFuelCategory(string fuel) { fuelCategory = fuel; }

    void showVehicleInfo() override {
        Vehicle::showVehicleInfo();
        cout << "Fuel Type: " << fuelCategory << endl;
    }
};

// Multilevel Inheritance: ElectricCar inherits from Car
class ElectricCar : public Car {
protected:
    double batteryPower;

public:
    ElectricCar(string code = "", string b = "", string model = "", int year = 0, 
                string fuel = "", double battery = 0.0) 
        : Car(code, b, model, year, fuel) {
        batteryPower = battery;
    }

    double getBatteryPower() const { return batteryPower; }
    void setBatteryPower(double battery) { batteryPower = battery; }

    void showVehicleInfo() override {
        Car::showVehicleInfo();
        cout << "Battery Capacity: " << batteryPower << " kWh" << endl;
    }
};

// Base class for Multiple Inheritance
class Aircraft {
protected:
    double maxFlightRange;

public:
    Aircraft(double range = 0.0) {
        maxFlightRange = range;
    }

    double getMaxFlightRange() const { return maxFlightRange; }
    void setMaxFlightRange(double range) { maxFlightRange = range; }

    virtual void showAircraftInfo() {
        cout << "Flight Range: " << maxFlightRange << " km" << endl;
    }
};

// Multiple Inheritance: FlyingCar inherits from both Car and Aircraft
class FlyingCar : public Car, public Aircraft {
public:
    FlyingCar(string code = "", string b = "", string model = "", int year = 0,
              string fuel = "", double range = 0.0) 
        : Car(code, b, model, year, fuel), Aircraft(range) {}

    void showVehicleInfo() override {
        Car::showVehicleInfo();
        showAircraftInfo();
    }
};

// Multilevel Inheritance: SportsCar inherits from ElectricCar
class SportsCar : public ElectricCar {
private:
    int maximumSpeed;

public:
    SportsCar(string code = "", string b = "", string model = "", int year = 0,
              string fuel = "", double battery = 0.0, int speed = 0) 
        : ElectricCar(code, b, model, year, fuel, battery) {
        maximumSpeed = speed;
    }

    int getMaximumSpeed() const { return maximumSpeed; }
    void setMaximumSpeed(int speed) { maximumSpeed = speed; }

    void showVehicleInfo() override {
        ElectricCar::showVehicleInfo();
        cout << "Top Speed: " << maximumSpeed << " km/h" << endl;
    }
};

// Hierarchical Inheritance: Sedan inherits from Car
class Sedan : public Car {
private:
    int trunkCapacity;

public:
    Sedan(string code = "", string b = "", string model = "", int year = 0,
          string fuel = "", int trunk = 0) 
        : Car(code, b, model, year, fuel) {
        trunkCapacity = trunk;
    }

    int getTrunkCapacity() const { return trunkCapacity; }
    void setTrunkCapacity(int trunk) { trunkCapacity = trunk; }

    void showVehicleInfo() override {
        Car::showVehicleInfo();
        cout << "Trunk Capacity: " << trunkCapacity << " liters" << endl;
    }
};

// Hierarchical Inheritance: SUV inherits from Car
class SUV : public Car {
private:
    bool offRoadCapable;

public:
    SUV(string code = "", string b = "", string model = "", int year = 0,
        string fuel = "", bool offroad = false) 
        : Car(code, b, model, year, fuel) {
        offRoadCapable = offroad;
    }

    bool getOffRoadCapable() const { return offRoadCapable; }
    void setOffRoadCapable(bool offroad) { offRoadCapable = offroad; }

    void showVehicleInfo() override {
        Car::showVehicleInfo();
        cout << "Off-Road Capable: " << (offRoadCapable ? "Yes" : "No") << endl;
    }
};

// VehicleRegistry Management Class
class VehicleRegistry {
private:
    Vehicle* vehicleDatabase[100];
    int registeredVehicles;

public:
    VehicleRegistry() {
        registeredVehicles = 0;
        for(int i = 0; i < 100; i++) {
            vehicleDatabase[i] = nullptr;
        }
    }

    ~VehicleRegistry() {
        for(int i = 0; i < registeredVehicles; i++) {
            delete vehicleDatabase[i];
        }
    }

    void registerVehicle() {
        if(registeredVehicles >= 100) {
            cout << "Registry is full!" << endl;
            return;
        }

        int vehicleType;
        cout << "\nSelect Vehicle Type:" << endl;
        cout << "1. Regular Car" << endl;
        cout << "2. Electric Car" << endl;
        cout << "3. Flying Car" << endl;
        cout << "4. Sports Car" << endl;
        cout << "5. Sedan" << endl;
        cout << "6. SUV" << endl;
        cout << "Enter choice: ";
        cin >> vehicleType;

        string code, brand, model, fuel;
        int year;
        
        cout << "Enter Vehicle Code: ";
        cin >> code;
        cout << "Enter Brand: ";
        cin >> brand;
        cout << "Enter Model: ";
        cin >> model;
        cout << "Enter Year: ";
        cin >> year;

        switch(vehicleType) {
            case 1: {
                cout << "Enter Fuel Type: ";
                cin >> fuel;
                vehicleDatabase[registeredVehicles] = new Car(code, brand, model, year, fuel);
                break;
            }
            case 2: {
                cout << "Enter Fuel Type: ";
                cin >> fuel;
                double battery;
                cout << "Enter Battery Capacity (kWh): ";
                cin >> battery;
                vehicleDatabase[registeredVehicles] = new ElectricCar(code, brand, model, year, fuel, battery);
                break;
            }
            case 3: {
                cout << "Enter Fuel Type: ";
                cin >> fuel;
                double range;
                cout << "Enter Flight Range (km): ";
                cin >> range;
                vehicleDatabase[registeredVehicles] = new FlyingCar(code, brand, model, year, fuel, range);
                break;
            }
            case 4: {
                cout << "Enter Fuel Type: ";
                cin >> fuel;
                double battery;
                int speed;
                cout << "Enter Battery Capacity (kWh): ";
                cin >> battery;
                cout << "Enter Top Speed (km/h): ";
                cin >> speed;
                vehicleDatabase[registeredVehicles] = new SportsCar(code, brand, model, year, fuel, battery, speed);
                break;
            }
            case 5: {
                cout << "Enter Fuel Type: ";
                cin >> fuel;
                int trunk;
                cout << "Enter Trunk Capacity (liters): ";
                cin >> trunk;
                vehicleDatabase[registeredVehicles] = new Sedan(code, brand, model, year, fuel, trunk);
                break;
            }
            case 6: {
                cout << "Enter Fuel Type: ";
                cin >> fuel;
                char offroad;
                cout << "Off-road capable? (y/n): ";
                cin >> offroad;
                vehicleDatabase[registeredVehicles] = new SUV(code, brand, model, year, fuel, offroad == 'y');
                break;
            }
            default:
                cout << "Invalid vehicle type!" << endl;
                return;
        }

        registeredVehicles++;
        cout << "Vehicle registered successfully!" << endl;
    }

    void displayAllVehicles() {
        if(registeredVehicles == 0) {
            cout << "No vehicles registered!" << endl;
            return;
        }

        cout << "\n=== Vehicle Registry Database ===" << endl;
        for(int i = 0; i < registeredVehicles; i++) {
            cout << "\nVehicle " << (i + 1) << ":" << endl;
            vehicleDatabase[i]->showVehicleInfo();
        }
        cout << "Total Registered Vehicles: " << Vehicle::getTotalVehicleCount() << endl;
    }

    void searchByCode(string searchCode) {
        bool found = false;
        cout << "\n=== Search Results ===" << endl;
        
        for(int i = 0; i < registeredVehicles; i++) {
            if(vehicleDatabase[i]->getVehicleCode() == searchCode) {
                cout << "Vehicle Found:" << endl;
                vehicleDatabase[i]->showVehicleInfo();
                found = true;
                break;
            }
        }

        if(!found) {
            cout << "Vehicle with code '" << searchCode << "' not found!" << endl;
        }
    }
};

int main() {
    VehicleRegistry registry;
    int choice;
    string searchCode;

    do {
        cout << "\n*** VEHICLE REGISTRY SYSTEM ***" << endl;
        cout << "1. Register New Vehicle" << endl;
        cout << "2. View All Vehicles" << endl;
        cout << "3. Search by Vehicle Code" << endl;
        cout << "4. Exit System" << endl;
        cout << "Select option: ";
        cin >> choice;

        switch(choice) {
            case 1:
                registry.registerVehicle();
                break;
            case 2:
                registry.displayAllVehicles();
                break;
            case 3:
                cout << "Enter Vehicle Code to search: ";
                cin >> searchCode;
                registry.searchByCode(searchCode);
                break;
            case 4:
                cout << "Thank you for using Vehicle Registry System!" << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while(choice != 4);

    return 0;
}