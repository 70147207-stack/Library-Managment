#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;
class Book {
private:
    int id;
    char title[100];
    char author[100];
    int isIssued;
public:
    Book() {
        id = 0;
        strcpy(title, "");
        strcpy(author, "");
        isIssued = 0;
    }
    Book(int i, const char* t, const char* a) {
        id = i;
        strcpy(title, t);
        strcpy(author, a);
        isIssued = 0;
    }
    int getId() {
        return id;
    }
    const char* getTitle() {
        return title;
    }
    const char* getAuthor() {
        return author;
    }
    int getIssuedStatus() {
        return isIssued;
    }
    void setIssued(int status) {
        isIssued = status;
    }
    void display() {
        cout << id;
        int temp = id;
        int idLen = (id == 0) ? 1 : 0;
        while (temp > 0) {
            idLen++;
            temp /= 10;
        }
        for (int i = idLen; i < 10; i++) {
            cout << " ";
        }
        int tLen = 0;
        while (title[tLen] != '\0') {
            tLen++;
        }
        cout << title;
        for (int i = tLen; i < 30; i++) {
            cout << " ";
        }
        int aLen = 0;
        while (author[aLen] != '\0') {
            aLen++;
        }
        cout << author;
        for (int i = aLen; i < 30; i++) {
            cout << " ";
        }
        if (isIssued) {
            cout << "Issued";
        }
        else {
            cout << "Available";
        }
        cout << endl;
    }
};
class Library {
private:
    Book books[100];
    int bookCount;
    const char* filename;

    void loadFromFile() {
        bookCount = 0;
        ifstream inFile(filename, ios::binary);
        if (!inFile) {
            return;
        }
        while (bookCount < 100 && inFile.read((char*)&books[bookCount], sizeof(Book))) {
            bookCount++;
        }
        inFile.close();
    }

    void saveToFile() {
        ofstream outFile(filename, ios::binary | ios::trunc);
        if (!outFile) {
            return;
        }
        for (int i = 0; i < bookCount; i++) {
            outFile.write((char*)&books[i], sizeof(Book));
        }
        outFile.close();
    }

    void printLine() {
        for (int i = 0; i < 85; i++) {
            cout << "-";
        }
        cout << endl;
    }

public:
    Library() {
        filename = "library_data.dat";
        loadFromFile();
    }

    void addBook() {
        if (bookCount >= 100) {
            cout << "Library storage maximum capacity reached." << endl;
            return;
        }

        int id;
        char title[100];
        char author[100];

        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();

        for (int i = 0; i < bookCount; i++) {
            if (books[i].getId() == id) {
                cout << "Operation failed: A book with this ID already exists." << endl;
                return;
            }
        }

        cout << "Enter Book Title: ";
        cin.getline(title, 100);
        cout << "Enter Author Name: ";
        cin.getline(author, 100);

        books[bookCount] = Book(id, title, author);
        bookCount++;
        saveToFile();
        cout << "Book recorded successfully." << endl;
    }

    void displayAll() {
        if (bookCount == 0) {
            cout << "No records available." << endl;
            return;
        }

        cout << endl;
        printLine();
        cout << "ID        Title                         Author                        Status" << endl;
        printLine();
        for (int i = 0; i < bookCount; i++) {
            books[i].display();
        }
        printLine();
    }

    void searchBook() {
        int id;
        cout << "Enter Book ID to search: ";
        cin >> id;

        for (int i = 0; i < bookCount; i++) {
            if (books[i].getId() == id) {
                cout << "\nRecord matches found:" << endl;
                books[i].display();
                return;
            }
        }
        cout << "No matching record found for ID: " << id << endl;
    }

    void issueBook() {
        int id;
        cout << "Enter Book ID to issue: ";
        cin >> id;

        for (int i = 0; i < bookCount; i++) {
            if (books[i].getId() == id) {
                if (books[i].getIssuedStatus() == 1) {
                    cout << "Transaction denied: Book is currently outstanding." << endl;
                }
                else {
                    books[i].setIssued(1);
                    saveToFile();
                    cout << "Transaction processed: Book is successfully issued." << endl;
                }
                return;
            }
        }
        cout << "Transaction denied: Target record non-existent." << endl;
    }

    void returnBook() {
        int id;
        cout << "Enter Book ID to return: ";
        cin >> id;

        for (int i = 0; i < bookCount; i++) {
            if (books[i].getId() == id) {
                if (books[i].getIssuedStatus() == 0) {
                    cout << "Transaction denied: Book is already inside the inventory." << endl;
                }
                else {
                    books[i].setIssued(0);
                    saveToFile();
                    cout << "Transaction processed: Book returned safely." << endl;
                }
                return;
            }
        }
        cout << "Transaction denied: Target record non-existent." << endl;
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n===============================" << endl;
        cout << "   Library Management System" << endl;
        cout << "===============================" << endl;
        cout << "1. Create Book Entry" << endl;
        cout << "2. Catalog Overview" << endl;
        cout << "3. Filter / Search Book" << endl;
        cout << "4. Process Book Issue" << endl;
        cout << "5. Process Book Return" << endl;
        cout << "6. Terminate Application" << endl;
        cout << "Enter System Selection: ";
        cin >> choice;

        switch (choice) {
        case 1:
            lib.addBook();
            break;
        case 2:
            lib.displayAll();
            break;
        case 3:
            lib.searchBook();
            break;
        case 4:
            lib.issueBook();
            break;
        case 5:
            lib.returnBook();
            break;
        case 6:
            cout << "Application lifecycle terminated cleanly." << endl;
            break;
        default:
            cout << "Invalid criteria selected. Please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}