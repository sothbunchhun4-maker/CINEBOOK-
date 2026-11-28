#include "UserAccount.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

static string escapeCSVField(const string& input) {
    string escaped;
    for (char ch : input) {
        if (ch == '\n') {
            escaped += "\\n";
        } else if (ch == '\r') {
            continue;
        } else if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    return "\"" + escaped + "\"";
}

static string unescapeNewlines(const string& input) {
    string out;
    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] == '\\' && i + 1 < input.size() && input[i + 1] == 'n') {
            out += '\n';
            i++;
        } else {
            out += input[i];
        }
    }
    return out;
}

static vector<string> parseCSVLine(const string& line) {
    vector<string> fields;
    string field;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field += '"';
                    i++;
                } else {
                    inQuotes = false;
                }
            } else {
                field += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(field);
                field.clear();
            } else if (ch != '\r') {
                field += ch;
            }
        }
    }
    fields.push_back(field);
    return fields;
}

static bool isValidEmail(const string& email) {
    size_t atPos = email.find('@');
    if (atPos == string::npos || atPos == 0) {
        return false;
    }
    size_t dotPos = email.find('.', atPos + 1);
    if (dotPos == string::npos || dotPos == atPos + 1 || dotPos == email.size() - 1) {
        return false;
    }
    return email.find(' ') == string::npos;
}

UserNode::UserNode(string u, string p, string f, string em, string ph, int a) {
    username = u;
    password = p;
    fullName = f;
    email = em;
    phone = ph;
    age = a;
    bookingHistory = "";
    next = nullptr;
}

UserAccount::UserAccount(string file) {
    fileName = file;
    head = nullptr;
    current = nullptr;
    loadUsers();
}

UserAccount::~UserAccount() {
    UserNode* temp = head;
    while (temp != nullptr) {
        UserNode* nextUser = temp->next;
        delete temp;
        temp = nextUser;
    }
}

void UserAccount::loadUsers() {
    ifstream file(fileName);
    if (!file.is_open()) {
        return;
    }

    string line;
    bool isFirstLine = true;
    UserNode* tail = nullptr;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        if (isFirstLine) {
            isFirstLine = false;
            continue; // skip header row
        }

        vector<string> cols = parseCSVLine(line);
        if (cols.size() < 6) {
            continue;
        }

        int parsedAge = 0;
        try {
            parsedAge = stoi(cols[5]);
        } catch (...) {
            continue;
        }

        UserNode* loadedUser = new UserNode(cols[0], cols[1], cols[2], cols[3], cols[4], parsedAge);
        if (cols.size() >= 7) {
            loadedUser->bookingHistory = unescapeNewlines(cols[6]);
        }

        if (head == nullptr) {
            head = loadedUser;
            tail = loadedUser;
        } else {
            tail->next = loadedUser;
            tail = loadedUser;
        }
    }

    file.close();
}

void UserAccount::saveUsers() {
    ofstream outfile(fileName, ios::trunc);
    if (!outfile.is_open()) {
        cout << "Error: could not save user data to " << fileName << endl;
        return;
    }

    outfile << "Username,Password,FullName,Email,Phone,Age,BookingHistory\n";

    UserNode* temp = head;
    while (temp != nullptr) {
        outfile << escapeCSVField(temp->username) << ","
                << escapeCSVField(temp->password) << ","
                << escapeCSVField(temp->fullName) << ","
                << escapeCSVField(temp->email) << ","
                << escapeCSVField(temp->phone) << ","
                << temp->age << ","
                << escapeCSVField(temp->bookingHistory) << "\n";
        temp = temp->next;
    }

    outfile.close();
}

bool UserAccount::registerUser(string u, string p, string f, string em, string ph, int a) {
    try {
        if (a >= 18) {
            cout << "Age verified! You can register.\n";
        } else {
            throw(a);
        }
    } catch (int age) {
        cout << "Access denied - You must be at least 18 years old.\n";
        cout << "Your age is " << age << endl;
        return false;
    }

    if (f.empty() || u.empty() || p.empty() || ph.empty()) {
        cout << "Registration failed: fields cannot be empty." << endl;
        return false;
    }

    if (!isValidEmail(em)) {
        cout << "Invalid email format! Example: name@example.com" << endl;
        return false;
    }

    UserNode* temp = head;
    while (temp != nullptr) {
        if (temp->username == u) {
            cout << "Username already exists! Please choose another name." << endl;
            return false;
        }
        if (temp->email == em) {
            cout << "Email is already registered! Please login or use another email." << endl;
            return false;
        }
        temp = temp->next;
    }

    UserNode* newUser = new UserNode(u, p, f, em, ph, a);

    if (head == nullptr) {
        head = newUser;
    } else {
        temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newUser;
    }

    current = newUser;
    saveUsers();
    cout << "Account created & saved! Welcome, " << current->fullName << "!" << endl;
    return true;
}

bool UserAccount::login(string u, string p) {
    UserNode* temp = head;
    while (temp != nullptr) {
        if (temp->username == u && temp->password == p) {
            current = temp;
            cout << "Login successful! Welcome back, " << current->fullName << "!" << endl;
            return true;
        }
        temp = temp->next;
    }
    cout << "Invalid username or password!" << endl;
    return false;
}

void UserAccount::logout() {
    if (current == nullptr) {
        cout << "You are not logged in." << endl;
        return;
    }
    cout << "Goodbye, " << current->fullName << "! Logged out." << endl;
    current = nullptr;
}

void UserAccount::showProfile() {
    if (current == nullptr) {
        cout << "No user logged in." << endl;
        return;
    }

    cout << endl;
    cout << "_____ USER PROFILE _____" << endl;
    cout << "Full Name : " << current->fullName << endl;
    cout << "Username  : " << current->username << endl;
    cout << "Email     : " << current->email << endl;
    cout << "Age       : " << current->age << endl;
    cout << "Phone     : " << current->phone << endl;
    cout << "_____ Booking History _____" << endl;
    if (current->bookingHistory == "") {
        cout << "No tickets booked yet." << endl;
    } else {
        cout << current->bookingHistory;
    }
    cout << "___________________________" << endl;
}

void UserAccount::addHistory(string record) {
    if (current != nullptr) {
        current->bookingHistory += "- " + record + "\n";
        saveUsers();
    }
}

bool UserAccount::isLoggedIn() {
    return current != nullptr;
}
