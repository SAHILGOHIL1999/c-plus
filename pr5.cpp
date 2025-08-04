#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// Abstract Base Class
class LibraryItem {
protected:
    string itemTitle;
    string authorName;
    string returnDate;
    bool checkedOutStatus;

public:
    // Constructor
    LibraryItem(string title = "", string author = "", string date = "") {
        itemTitle = title;
        authorName = author;
        returnDate = date;
        checkedOutStatus = false;
    }

    // Virtual destructor
    virtual ~LibraryItem() {}

    // Getters
    string getItemTitle() const { return itemTitle; }
    string getAuthorName() const { return authorName; }
    string getReturnDate() const { return returnDate; }
    bool getCheckedOutStatus() const { return checkedOutStatus; }

    // Setters
    void setItemTitle(string title) { itemTitle = title; }
    void setAuthorName(string author) { authorName = author; }
    void setReturnDate(string date) { returnDate = date; }

    // Pure virtual functions (abstraction)
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;
};

// Derived Class: Book
class Book : public LibraryItem {
private:
    string isbnCode;
    int totalPages;

public:
    Book(string title = "", string author = "", string date = "", 
         string isbn = "", int pages = 0) 
         : LibraryItem(title, author, date) {
        isbnCode = isbn;
        totalPages = pages;
    }

    string getIsbnCode() const { return isbnCode; }
    int getTotalPages() const { return totalPages; }
    void setIsbnCode(string isbn) { isbnCode = isbn; }
    void setTotalPages(int pages) { 
        if(pages < 0) {
            throw invalid_argument("Pages cannot be negative");
        }
        totalPages = pages; 
    }

    void checkOut() override {
        if (!checkedOutStatus) {
            checkedOutStatus = true;
            cout << "Book '" << itemTitle << "' has been checked out successfully!" << endl;
        } else {
            cout << "Book is already checked out!" << endl;
        }
    }

    void returnItem() override {
        if (checkedOutStatus) {
            checkedOutStatus = false;
            cout << "Book '" << itemTitle << "' has been returned successfully!" << endl;
        } else {
            cout << "Book was not checked out!" << endl;
        }
    }

    void displayDetails() override {
        cout << "\n=== BOOK DETAILS ===" << endl;
        cout << "Title: " << itemTitle << endl;
        cout << "Author: " << authorName << endl;
        cout << "ISBN: " << isbnCode << endl;
        cout << "Pages: " << totalPages << endl;
        cout << "Status: " << (checkedOutStatus ? "Checked Out" : "Available") << endl;
        if (checkedOutStatus) {
            cout << "Due Date: " << returnDate << endl;
        }
    }
};

// Derived Class: DVD
class DVD : public LibraryItem {
private:
    int durationMinutes;
    string genre;

public:
    DVD(string title = "", string author = "", string date = "", 
        int duration = 0, string movieGenre = "") 
        : LibraryItem(title, author, date) {
        durationMinutes = duration;
        genre = movieGenre;
    }

    int getDurationMinutes() const { return durationMinutes; }
    string getGenre() const { return genre; }
    void setDurationMinutes(int duration) { 
        if(duration < 0) {
            throw invalid_argument("Duration cannot be negative");
        }
        durationMinutes = duration; 
    }
    void setGenre(string movieGenre) { genre = movieGenre; }

    void checkOut() override {
        if (!checkedOutStatus) {
            checkedOutStatus = true;
            cout << "DVD '" << itemTitle << "' has been checked out successfully!" << endl;
        } else {
            cout << "DVD is already checked out!" << endl;
        }
    }

    void returnItem() override {
        if (checkedOutStatus) {
            checkedOutStatus = false;
            cout << "DVD '" << itemTitle << "' has been returned successfully!" << endl;
        } else {
            cout << "DVD was not checked out!" << endl;
        }
    }

    void displayDetails() override {
        cout << "\n=== DVD DETAILS ===" << endl;
        cout << "Title: " << itemTitle << endl;
        cout << "Director: " << authorName << endl;
        cout << "Duration: " << durationMinutes << " minutes" << endl;
        cout << "Genre: " << genre << endl;
        cout << "Status: " << (checkedOutStatus ? "Checked Out" : "Available") << endl;
        if (checkedOutStatus) {
            cout << "Due Date: " << returnDate << endl;
        }
    }
};

// Derived Class: Magazine
class Magazine : public LibraryItem {
private:
    int issueNumber;
    string publicationMonth;

public:
    Magazine(string title = "", string author = "", string date = "", 
             int issue = 0, string month = "") 
             : LibraryItem(title, author, date) {
        issueNumber = issue;
        publicationMonth = month;
    }

    int getIssueNumber() const { return issueNumber; }
    string getPublicationMonth() const { return publicationMonth; }
    void setIssueNumber(int issue) { 
        if(issue < 0) {
            throw invalid_argument("Issue number cannot be negative");
        }
        issueNumber = issue; 
    }
    void setPublicationMonth(string month) { publicationMonth = month; }

    void checkOut() override {
        if (!checkedOutStatus) {
            checkedOutStatus = true;
            cout << "Magazine '" << itemTitle << "' has been checked out successfully!" << endl;
        } else {
            cout << "Magazine is already checked out!" << endl;
        }
    }

    void returnItem() override {
        if (checkedOutStatus) {
            checkedOutStatus = false;
            cout << "Magazine '" << itemTitle << "' has been returned successfully!" << endl;
        } else {
            cout << "Magazine was not checked out!" << endl;
        }
    }

    void displayDetails() override {
        cout << "\n=== MAGAZINE DETAILS ===" << endl;
        cout << "Title: " << itemTitle << endl;
        cout << "Publisher: " << authorName << endl;
        cout << "Issue Number: " << issueNumber << endl;
        cout << "Publication Month: " << publicationMonth << endl;
        cout << "Status: " << (checkedOutStatus ? "Checked Out" : "Available") << endl;
        if (checkedOutStatus) {
            cout << "Due Date: " << returnDate << endl;
        }
    }
};

// Library Management System
class LibraryManagementSystem {
private:
    LibraryItem* libraryCollection[100];
    int totalItems;

public:
    LibraryManagementSystem() {
        totalItems = 0;
        for(int i = 0; i < 100; i++) {
            libraryCollection[i] = nullptr;
        }
    }

    ~LibraryManagementSystem() {
        for(int i = 0; i < totalItems; i++) {
            delete libraryCollection[i];
        }
    }

    void addLibraryItem() {
        if(totalItems >= 100) {
            cout << "Library catalog is full!" << endl;
            return;
        }

        try {
            int itemType;
            string title, author, date;

            cout << "\n=== Add New Item ===" << endl;
            cout << "1. Book" << endl;
            cout << "2. DVD" << endl;
            cout << "3. Magazine" << endl;
            cout << "Select item type: ";
            cin >> itemType;
            cin.ignore();

            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Author/Director/Publisher: ";
            getline(cin, author);

            switch(itemType) {
                case 1: {
                    string isbn;
                    int pages;
                    cout << "Enter ISBN: ";
                    getline(cin, isbn);
                    cout << "Enter Number of Pages: ";
                    cin >> pages;
                    libraryCollection[totalItems] = new Book(title, author, date, isbn, pages);
                    break;
                }
                case 2: {
                    int duration;
                    string genre;
                    cout << "Enter Duration (minutes): ";
                    cin >> duration;
                    cin.ignore();
                    cout << "Enter Genre: ";
                    getline(cin, genre);
                    libraryCollection[totalItems] = new DVD(title, author, date, duration, genre);
                    break;
                }
                case 3: {
                    int issue;
                    string month;
                    cout << "Enter Issue Number: ";
                    cin >> issue;
                    cin.ignore();
                    cout << "Enter Publication Month: ";
                    getline(cin, month);
                    libraryCollection[totalItems] = new Magazine(title, author, date, issue, month);
                    break;
                }
                default:
                    cout << "Invalid item type!" << endl;
                    return;
            }

            totalItems++;
            cout << "Item added to library successfully!" << endl;

        } catch (const invalid_argument& e) {
            cout << "Error: " << e.what() << endl;
        } catch (...) {
            cout << "An unexpected error occurred!" << endl;
        }
    }

    void displayAllItems() {
        if(totalItems == 0) {
            cout << "Library catalog is empty!" << endl;
            return;
        }

        cout << "\n=== LIBRARY CATALOG ===" << endl;
        for(int i = 0; i < totalItems; i++) {
            cout << "\nItem " << (i + 1) << ":" << endl;
            libraryCollection[i]->displayDetails();
        }
        cout << "\nTotal Items in Library: " << totalItems << endl;
    }

    void searchAndCheckout() {
        if(totalItems == 0) {
            cout << "No items available!" << endl;
            return;
        }

        string searchTitle;
        cout << "Enter item title to search: ";
        cin.ignore();
        getline(cin, searchTitle);

        LibraryItem* foundItem = searchItem(searchTitle);
        if(foundItem != nullptr) {
            foundItem->displayDetails();
            
            char choice;
            cout << "\nDo you want to check out this item? (y/n): ";
            cin >> choice;
            
            if(choice == 'y' || choice == 'Y') {
                string dueDate;
                cout << "Enter due date (DD/MM/YYYY): ";
                cin >> dueDate;
                foundItem->setReturnDate(dueDate);
                foundItem->checkOut();
            }
        } else {
            cout << "Item not found in library!" << endl;
        }
    }

    void returnLibraryItem() {
        if(totalItems == 0) {
            cout << "No items available!" << endl;
            return;
        }

        string searchTitle;
        cout << "Enter item title to return: ";
        cin.ignore();
        getline(cin, searchTitle);

        LibraryItem* foundItem = searchItem(searchTitle);
        if(foundItem != nullptr) {
            foundItem->returnItem();
        } else {
            cout << "Item not found in library!" << endl;
        }
    }

    LibraryItem* searchItem(string title) {
        for(int i = 0; i < totalItems; i++) {
            if(libraryCollection[i]->getItemTitle() == title) {
                return libraryCollection[i];
            }
        }
        return nullptr;
    }

    void demonstratePolymorphism() {
        cout << "\n=== POLYMORPHISM DEMONSTRATION ===" << endl;
        cout << "Processing all library items..." << endl;
        
        for(int i = 0; i < totalItems; i++) {
            cout << "\nItem " << (i + 1) << ":" << endl;
            libraryCollection[i]->displayDetails();
        }
    }
};

int main() {
    LibraryManagementSystem lms;
    int userChoice;

    cout << "*** WELCOME TO DIGITAL LIBRARY SYSTEM ***" << endl;

    do {
        cout << "\n=== LIBRARY MANAGEMENT MENU ===" << endl;
        cout << "1. Add New Item to Library" << endl;
        cout << "2. Display All Library Items" << endl;
        cout << "3. Search and Check Out Item" << endl;
        cout << "4. Return Library Item" << endl;
        cout << "5. Demonstrate Polymorphism" << endl;
        cout << "6. Exit Library System" << endl;
        cout << "Enter your choice: ";
        cin >> userChoice;

        switch(userChoice) {
            case 1:
                lms.addLibraryItem();
                break;
            case 2:
                lms.displayAllItems();
                break;
            case 3:
                lms.searchAndCheckout();
                break;
            case 4:
                lms.returnLibraryItem();
                break;
            case 5:
                lms.demonstratePolymorphism();
                break;
            case 6:
                cout << "Thank you for using the Library Management System!" << endl;
                break;
            default:
                cout << "Invalid choice! Please select 1-6." << endl;
        }
    } while(userChoice != 6);

    return 0;
}