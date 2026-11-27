#ifndef USER_ACCOUNT_H
#define USER_ACCOUNT_H

#include <string>
using namespace std;

class UserNode {
public:
    string username;
    string password;
    string fullName;
    string email;
    int age;
    string phone;
    string bookingHistory;
    UserNode* next;

    UserNode(string u, string p, string f, string em ,string ph , int a);
};

class UserAccount {
public:
    UserNode* head;
    UserNode* current;

    UserAccount();
    ~UserAccount();

    bool registerUser(string u, string p, string f, string em ,string ph , int a);
    void login(string u, string p);
    void logout();
    void showProfile();
    void addHistory(string record);
    bool isLoggedIn();
};

#endif
