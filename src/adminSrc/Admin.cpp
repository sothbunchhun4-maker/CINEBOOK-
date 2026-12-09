#include "Admin.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

static void clearBadInput() {
    cin.clear();
    cin.ignore(100, '\n');
}

Admin::Admin(string file) {
    fileName = file;
    currentAdmin = "";
    loggedIn = false;
    loadAdmins();
}

void Admin::loadAdmins() {
    ifstream file(fileName);
    if (file.is_open()) {
        string line;
        getline(file, line); // skip header row

        while (getline(file, line)) {
            if (line.empty()) continue;
            if (line.back() == '\r') line.pop_back();

            // .back() is a built-in std::string (and std::vector) function that returns the last element — for a string, that's the last character.
            //If the last character of line is a hidden Windows carriage return ('\r'), pop_back() 
            //deletes it so "admin123\r" becomes clean "admin123"
            
            stringstream ss(line);
            string u, p;
            getline(ss, u, ',');
            getline(ss, p);
            if (!u.empty() && !p.empty()) {
                admins.push_back({u, p});
            }
        }
        file.close();
    }

    // Create default admin account if admins.csv is missing or empty
    if (admins.empty()) {
        admins.push_back({"admin", "admin123"});
        saveAdmins();
    }
}

void Admin::saveAdmins() {
    ofstream outfile(fileName);
    if (!outfile.is_open()) {
        cout << "Error: could not save admin data to " << fileName << " (make sure the data/ folder exists)." << endl;
        return;
    }

    outfile << "Username,Password\n";
     for (const AdminAccount &acc : admins) {
        outfile << acc.username << "," << acc.password << "\n";
    }

    outfile.close();
}

bool Admin::login(string username, string password) {
    for (const AdminAccount &acc : admins) {
        if (acc.username == username && acc.password == password) {
            loggedIn = true;
            currentAdmin = acc.username;
            cout << "Admin login successful! Welcome, " << currentAdmin << "." << endl;
            return true;
        }
    }

    cout << "Invalid admin username or password!" << endl;
    return false;
}

void Admin::logout() {
    if (loggedIn) {
        loggedIn = false;
        currentAdmin = "";
        cout << "Admin logged out." << endl;
    }
}

bool Admin::isLoggedIn() {
    return loggedIn;
}

string Admin::getCurrentAdmin() {
    return currentAdmin;
}

bool Admin::addAdmin(bool autoLogin) {
    string username, password;
    cout << "New Admin Username: "; cin >> username;
    cout << "New Admin Password: "; cin >> password;

    if (username.find(',') != string::npos || password.find(',') != string::npos) {
        cout << "Failed: commas (,) are not allowed." << endl;
        return false;
    }

    for (const AdminAccount &acc : admins) {
        if (acc.username == username) {
            cout << "That admin username already exists!" << endl;
            return false;
        }
    }

    admins.push_back({username, password});
    saveAdmins();
    cout << "New admin \"" << username << "\" added and saved!" << endl;

    if (autoLogin) {
        loggedIn = true;
        currentAdmin = username;
    }
    return true;
}

void Admin::changePassword(){
    if (!loggedIn) return;

    string oldPass, newPass;
    cout << "Current Password: "; cin >> oldPass;

    for (AdminAccount &acc : admins) {
        if (acc.username == currentAdmin) {
            if (acc.password != oldPass) {
                cout << "Incorrect current password!" << endl;
                return;
            }

            cout << "New Password: "; cin >> newPass;
            if (newPass.find(',') != string::npos) {
                cout << "Failed: commas (,) are not allowed." << endl;
                return;
            }

            acc.password = newPass;
            saveAdmins();
            cout << "Admin password updated!" << endl;
            return;
        }
    }
}

void Admin::addMovie(MovieList &movies) {
    string title;
    double price;
    int duration;

    cin.ignore(100, '\n');
    cout << "Movie title: ";
    getline(cin, title);

    if (title.empty()) {
        cout << "Title cannot be empty!" << endl;
        return;
    }

    cout << "Ticket price ($): ";
    while (!(cin >> price) || price < 0) {
        clearBadInput();
        cout << "Please enter a valid price (0 or higher): ";
    }

    cout << "Duration (mins): ";
    while (!(cin >> duration) || duration <= 0) {
        clearBadInput();
        cout << "Please enter a positive number of minutes: ";
    }

    movies.addMovie(title, price, duration);
    cout << "Movie added!" << endl;
}

void Admin::editMovie(MovieList &movies) {
    if (movies.isEmpty()) {
        cout << "\nNo movies available to edit." << endl;
        return;
    }

    movies.showMovies();

    int movieNum;
    cout << "Enter movie number to edit: ";
    if (!(cin >> movieNum)) {
        clearBadInput();
        cout << "Invalid movie number!" << endl;
        return;
    }

    MovieNode* selected = movies.getMovie(movieNum);
    if (selected == nullptr) {
        cout << "Movie not found!" << endl;
        return;
    }

    string newTitle;
    double newPrice;
    int newDuration;

    cin.ignore(100, '\n');
    cout << "New title (current: " << selected->title << "): ";
    getline(cin, newTitle);
    if (newTitle.empty()) {
        newTitle = selected->title;
    }

    cout << "New price (current: $" << selected->price << "): ";
    while (!(cin >> newPrice) || newPrice < 0) {
        clearBadInput();
        cout << "Please enter a valid price (0 or higher): ";
    }

    cout << "New duration in mins (current: " << selected->duration << "): ";
    while (!(cin >> newDuration) || newDuration <= 0) {
        clearBadInput();
        cout << "Please enter a positive number of minutes: ";
    }

    if (movies.editMovie(movieNum, newTitle, newPrice, newDuration)) {
        cout << "Movie updated!" << endl;
    } else {
        cout << "Failed to update movie." << endl;
    }
}

void Admin::deleteMovie(MovieList &movies) {
    if (movies.isEmpty()) {
        cout << "\nNo movies available to delete." << endl;
        return;
    }

    movies.showMovies();

    int movieNum;
    cout << "Enter movie number to delete: ";
    if (!(cin >> movieNum)) {
        clearBadInput();
        cout << "Invalid movie number!" << endl;
        return;
    }

    MovieNode* selected = movies.getMovie(movieNum);
    if (selected == nullptr) {
        cout << "Movie not found!" << endl;
        return;
    }

    char confirm;
    cout << "Delete \"" << selected->title << "\"? (Y/N): " ;cin >> confirm;

    if (toupper(confirm) != 'Y') {
        cout << "Delete cancelled." << endl;
        return;
    }

    if (movies.deleteMovie(movieNum)) {
        cout << "Movie deleted!" << endl;
    } else {
        cout << "Could not delete movie." << endl;
    }
}

void Admin::showSeatSummary(Auditorium &room) {
    room.showSeats();

    int booked = room.countBookedSeats();
    int total = 50; // 5 rows x 10 columns
    int available = total - booked;

    cout << "\nBooked    : " << booked << " / " << total << endl;
    cout << "Available : " << available << " / " << total << endl;
}

void Admin::resetAuditorium(Auditorium &room, SeatStack &undo) {
    char confirm;
    cout << "Reset all seats to available? (Y/N): "; cin >> confirm;

    if (toupper(confirm) != 'Y') {
        cout << "Reset cancelled." << endl;
        return;
    }

    room.resetSeats();
    undo.clear();
    cout << "All seats are now available." << endl;
}

void Admin::viewAllUsers(UserAccount &user) {
    cout << "\n_____ Registered Users _____" << endl;

    if (user.head == nullptr) {
        cout << "No registered users yet." << endl;
        cout << "____________________________" << endl;
        return;
    }

    UserNode* temp = user.head;
    int count = 0;

    while (temp != nullptr) {
        count++;
        cout << count << ". " << temp->fullName
             << " (@" << temp->username << ") | "
             << temp->email << " | "
             << temp->phone << " | Age: " << temp->age << endl;
        temp = temp->next;
    }

    cout << "Total users: " << count << endl;
    cout << "____________________________" << endl;
}
