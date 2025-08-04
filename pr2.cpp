#include <iostream>
#include <cstring>
using namespace std;

class TrainInfo {
private:
    int trainID;
    char trainTitle[50];
    char startStation[50];
    char endStation[50];
    char departureTime[10];
    static int trainCounter;

public:
    // Default Constructor
    TrainInfo() {
        trainID = 0;
        strcpy(trainTitle, "");
        strcpy(startStation, "");
        strcpy(endStation, "");
        strcpy(departureTime, "");
        trainCounter++;
    }

    // Parameterized Constructor
    TrainInfo(int id, const char* name, const char* source, const char* dest, const char* time) {
        trainID = id;
        strcpy(trainTitle, name);
        strcpy(startStation, source);
        strcpy(endStation, dest);
        strcpy(departureTime, time);
        trainCounter++;
    }

    // Destructor
    ~TrainInfo() {
        trainCounter--;
    }

    // Getters
    int getTrainID() const { return trainID; }
    const char* getTrainTitle() const { return trainTitle; }
    const char* getStartStation() const { return startStation; }
    const char* getEndStation() const { return endStation; }
    const char* getDepartureTime() const { return departureTime; }
    static int getTrainCounter() { return trainCounter; }

    // Setters
    void setTrainID(int id) { trainID = id; }
    void setTrainTitle(const char* name) { strcpy(trainTitle, name); }
    void setStartStation(const char* source) { strcpy(startStation, source); }
    void setEndStation(const char* dest) { strcpy(endStation, dest); }
    void setDepartureTime(const char* time) { strcpy(departureTime, time); }

    // Input train details
    void inputTrainInfo() {
        cout << "Enter Train ID: ";
        cin >> trainID;
        cin.ignore();
        cout << "Enter Train Name: ";
        cin.getline(trainTitle, 50);
        cout << "Enter Source Station: ";
        cin.getline(startStation, 50);
        cout << "Enter Destination Station: ";
        cin.getline(endStation, 50);
        cout << "Enter Departure Time: ";
        cin.getline(departureTime, 10);
    }

    // Display train details
    void displayTrainInfo() const {
        cout << "Train ID: " << trainID << endl;
        cout << "Train Name: " << trainTitle << endl;
        cout << "Source: " << startStation << endl;
        cout << "Destination: " << endStation << endl;
        cout << "Departure Time: " << departureTime << endl;
        cout << "------------------------" << endl;
    }
};

// Initialize static member
int TrainInfo::trainCounter = 0;

class RailwayManager {
private:
    TrainInfo trainList[100];
    int totalTrainRecords;

public:
    // Constructor
    RailwayManager() {
        totalTrainRecords = 0;
    }

    // Add new train record
    void addNewTrain() {
        if (totalTrainRecords < 100) {
            cout << "\n=== Adding New Train Record ===" << endl;
            trainList[totalTrainRecords].inputTrainInfo();
            totalTrainRecords++;
            cout << "Train record added successfully!" << endl;
        } else {
            cout << "Maximum train capacity reached!" << endl;
        }
    }

    // Display all train records
    void showAllTrains() {
        if (totalTrainRecords == 0) {
            cout << "No train records available!" << endl;
            return;
        }

        cout << "\n=== All Train Records ===" << endl;
        for (int idx = 0; idx < totalTrainRecords; idx++) {
            cout << "Train Record " << (idx + 1) << ":" << endl;
            trainList[idx].displayTrainInfo();
        }
        cout << "Total Trains in System: " << TrainInfo::getTrainCounter() << endl;
    }

    // Search train by ID
    void findTrainByID(int searchID) {
        bool isFound = false;
        cout << "\n=== Search Results ===" << endl;
        
        for (int idx = 0; idx < totalTrainRecords; idx++) {
            if (trainList[idx].getTrainID() == searchID) {
                cout << "Train Found!" << endl;
                trainList[idx].displayTrainInfo();
                isFound = true;
                break;
            }
        }

        if (!isFound) {
            cout << "Train with ID " << searchID << " not found in the system!" << endl;
        }
    }
};

int main() {
    RailwayManager railwaySystem;
    int menuOption, searchTrainID;

    // Adding some initial train data
    cout << "=== Railway System Initialization ===" << endl;
    cout << "Adding 3 default train records..." << endl;
    
    // You can add default trains here or let user add them
    
    do {
        cout << "\n*** Railway Reservation System Menu ***" << endl;
        cout << "1. Add New Train Record" << endl;
        cout << "2. Display All Train Records" << endl;
        cout << "3. Search Train by ID" << endl;
        cout << "4. Exit System" << endl;
        cout << "Enter your choice: ";
        cin >> menuOption;

        switch(menuOption) {
            case 1:
                railwaySystem.addNewTrain();
                break;

            case 2:
                railwaySystem.showAllTrains();
                break;

            case 3:
                cout << "Enter Train ID to search: ";
                cin >> searchTrainID;
                railwaySystem.findTrainByID(searchTrainID);
                break;

            case 4:
                cout << "Exiting Railway System. Have a safe journey!" << endl;
                break;

            default:
                cout << "Invalid option! Please select 1-4." << endl;
        }
    } while(menuOption != 4);

    return 0;
}