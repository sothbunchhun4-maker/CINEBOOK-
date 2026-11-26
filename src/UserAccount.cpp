#include "UserAccount.h"
#include <iostream>
using namespace std;

UserNode::UserNode(string u, string p, string f, string ph) {
    username = u;
    password = p;
    fullName = f;
    phone = ph;
    bookingHistory = "";
    next = nullptr;
}

UserAccount::UserAccount() {
    head = nullptr;
    current = nullptr;
}

UserAccount::~UserAccount() {
    UserNode* temp = head;
    while (temp != nullptr) {
        UserNode* nextUser = temp->next;
        delete temp;
        temp = nextUser;
    }
}

void UserAccount::registerUser(string u, string p, string f, string ph) {
    UserNode* temp = head;
    while (temp != nullptr) {
        if (temp->username == u) {
            cout << "Username already exists! Please choose another name." << endl;
            return;
        }
        temp = temp->next;
    }

    UserNode* newUser = new UserNode(u, p, f, ph);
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
    cout << "Account created! Welcome, " << current->fullName << "!" << endl;
}

void UserAccount::login(string u, string p) {
    UserNode* temp = head;
    while (temp != nullptr) {
        if (temp->username == u && temp->password == p) {
            current = temp;
            cout << "Login successful! Welcome back, " << current->fullName << "!" << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Invalid username or password!" << endl;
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
    }
}

bool UserAccount::isLoggedIn() {
    return current != nullptr;
}
