#include <iostream>
#include <iomanip>
using namespace std;

class TimeConverter {
private:
    int hrs, mins, secs;
    int totalSec;

public:
    // Default constructor
    TimeConverter() {
        hrs = 0;
        mins = 0;
        secs = 0;
        totalSec = 0;
    }

    // Method to convert seconds to HH:MM:SS format
    void convertSecondsToTime(int inputSeconds) {
        totalSec = inputSeconds;
        hrs = inputSeconds / 3600;
        inputSeconds %= 3600;
        mins = inputSeconds / 60;
        secs = inputSeconds % 60;
    }

    // Method to convert HH:MM:SS to total seconds
    void convertTimeToSeconds(int h, int m, int s) {
        hrs = h;
        mins = m;
        secs = s;
        totalSec = (h * 3600) + (m * 60) + s;
    }

    // Display time in HH:MM:SS format
    void displayTimeFormat() {
        cout << "HH:MM:SS => " << hrs << ":" 
             << setfill('0') << setw(2) << mins << ":" 
             << setfill('0') << setw(2) << secs << endl;
    }

    // Display total seconds
    void displayTotalSeconds() {
        cout << "Total seconds: " << totalSec << endl;
    }

    // Get user input for seconds conversion
    void getSecondsInput() {
        int inputSec;
        cout << "Enter total seconds: ";
        cin >> inputSec;
        convertSecondsToTime(inputSec);
    }

    // Get user input for time conversion
    void getTimeInput() {
        int h, m, s;
        cout << "Enter hours: ";
        cin >> h;
        cout << "Enter minutes: ";
        cin >> m;
        cout << "Enter seconds: ";
        cin >> s;
        convertTimeToSeconds(h, m, s);
    }
};

int main() {
    TimeConverter timeUtil;
    int userChoice;

    do {
        cout << "\n=== TIME CONVERTER MENU ===" << endl;
        cout << "1. Convert Seconds to HH:MM:SS" << endl;
        cout << "2. Convert HH:MM:SS to Seconds" << endl;
        cout << "3. Exit Program" << endl;
        cout << "Select your option: ";
        cin >> userChoice;

        switch(userChoice) {
            case 1:
                cout << "\n--- Seconds to Time Format ---" << endl;
                timeUtil.getSecondsInput();
                timeUtil.displayTimeFormat();
                break;

            case 2:
                cout << "\n--- Time Format to Seconds ---" << endl;
                timeUtil.getTimeInput();
                timeUtil.displayTotalSeconds();
                break;

            case 3:
                cout << "Thank you for using Time Converter!" << endl;
                break;

            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while(userChoice != 3);

    return 0;
}