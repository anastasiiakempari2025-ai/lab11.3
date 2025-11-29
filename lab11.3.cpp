#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// --- Структура для друга ---
struct FriendInfo {
    string lastName;
    string firstName;
    string phone;
    int birthday[3]; // day, month, year
};

// --- Введення нового друга ---
FriendInfo inputFriend() {
    FriendInfo f;
    cout << "Enter last name: ";
    cin >> f.lastName;
    cout << "Enter first name: ";
    cin >> f.firstName;
    cout << "Enter phone number: ";
    cin >> f.phone;

    int day, month, year;
    while (true) {
        cout << "Enter birthday (day month year): ";
        cin >> day >> month >> year;
        if (cin.fail() || day < 1 || day > 31 || month < 1 || month > 12 || year < 1900) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Try again.\n";
        }
        else break;
    }

    f.birthday[0] = day;
    f.birthday[1] = month;
    f.birthday[2] = year;
    return f;
}

// --- Додавання друга у файл ---
void appendFriendToFile(const string& filename, const FriendInfo& f) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << f.lastName << " " << f.firstName << " "
            << f.phone << " "
            << f.birthday[0] << " " << f.birthday[1] << " " << f.birthday[2] << endl;
        file.close();
    }
    else {
        cout << "Cannot open file to write!\n";
    }
}

// --- Перегляд списку друзів ---
void viewList(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Cannot open file!\n";
        return;
    }

    string last, first, phone;
    int day, month, year;

    cout << "\n====== FRIEND LIST ======\n";
    cout << left
        << setw(15) << "Last Name"
        << setw(15) << "First Name"
        << setw(15) << "Phone"
        << setw(12) << "Birthday" << endl;
    cout << "-----------------------------------------------------------\n";

    while (file >> last >> first >> phone >> day >> month >> year) {
        cout << left
            << setw(15) << last
            << setw(15) << first
            << setw(15) << phone
            << setfill('0') << setw(2) << day << "."
            << setw(2) << month << "."
            << setw(4) << year << setfill(' ') << endl;
    }

    file.close();
}

// --- Пошук друга за телефоном ---
void findFriendByPhone(const string& filename, const string& phone) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Cannot open file!\n";
        return;
    }

    string last, first, ph;
    int day, month, year;
    bool found = false;

    while (file >> last >> first >> ph >> day >> month >> year) {
        if (ph == phone) {
            cout << "\nFriend found:\n";
            cout << left
                << setw(15) << "Last Name"
                << setw(15) << "First Name"
                << setw(15) << "Phone"
                << setw(12) << "Birthday" << endl;
            cout << "-----------------------------------------------------------\n";
            cout << left
                << setw(15) << last
                << setw(15) << first
                << setw(15) << ph
                << setfill('0') << setw(2) << day << "."
                << setw(2) << month << "."
                << setw(4) << year << setfill(' ') << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "No friend found with this phone number.\n";
    }

    file.close();
}

// --- Меню програми ---
void menu(const string& filename) {
    int choice;
    do {
        cout << "\n====== MENU ======\n";
        cout << "1. Add friend\n";
        cout << "2. View friend list\n";
        cout << "3. Find friend by phone\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
        case 1: {
            FriendInfo f = inputFriend();
            appendFriendToFile(filename, f);
            break;
        }
        case 2:
            viewList(filename);
            break;
        case 3: {
            string phone;
            cout << "Enter phone number to search: ";
            cin >> phone;
            findFriendByPhone(filename, phone);
            break;
        }
        case 0:
            cout << "Exiting program.\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);
}

int main() {
    string filename;
    cout << "Enter filename for friend list: ";
    cin >> filename;

    // створюю файл, якщо його немає
    ofstream file(filename, ios::app);
    file.close();

    menu(filename);

    return 0;
}
