#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <vector>
#include "Movie.h"
#include "Auditorium.h"
#include "SeatStack.h"
#include "UserAccount.h"
using namespace std;

class AdminAccount {
    public:
    string username;
    string password;
};

class Admin {
private:
    string fileName;
    vector<AdminAccount> admins;
    string currentAdmin;
    bool loggedIn;

//   • Unknown size at compile time: We don't know how many admins will be in
//   data/admins.csv or registered later. Unlike a fixed array (AdminAccount admins[10]),
//   vector grows automatically whenever admins.push_back(...) is called.

    void loadAdmins();
    void saveAdmins();

public:
    Admin(string file = "data/admins.csv");

    bool login(string username, string password);
    void logout();
    bool isLoggedIn();
    string getCurrentAdmin();

    // Admin account management (saved to data/admins.csv)
    bool addAdmin(bool autoLogin = false);
    void changePassword();

    // Movie management (saved to data/movies.csv via MovieList)
    void addMovie(MovieList &movies);
    void editMovie(MovieList &movies);
    void deleteMovie(MovieList &movies);

    // Auditorium management
    void showSeatSummary(Auditorium &room);
    void resetAuditorium(Auditorium &room, SeatStack &undo);

    // User overview
    void viewAllUsers(UserAccount &user);
};

#endif
