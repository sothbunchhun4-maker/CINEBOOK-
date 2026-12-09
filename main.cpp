#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>

#include "BookingCSV.h"
#include "Movie.h"
#include "Auditorium.h"
#include "SeatStack.h"
#include "Ticket.h"
#include "UserAccount.h"
#include "Admin.h"
#include "BookingReport.h"

using namespace std;

// Clear bad input from cin so invalid entries don't break the next prompt
void clearInput() {
    cin.clear();
    cin.ignore(1000, '\n');
}

bool promptRegister(UserAccount &user) {
    string name, email, phone, username, password;
    int age;

    cin.ignore(1000, '\n');
    cout << "Full Name: ";
    getline(cin, name);

    cout << "Age: ";
    while (!(cin >> age)) {
        clearInput();
        cout << "Please enter a valid number for age: ";
    }

    cout << "Email: ";
    cin >> email;
    cout << "Phone: ";
    cin >> phone;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    return user.registerUser(username, password, name, email, phone, age);
}

bool promptLogin(UserAccount &user) {
    string email, password;
    cout << "Email: ";
    cin >> email;
    cout << "Password: ";
    cin >> password;

    return user.login(email, password);
}

void bookSeat(Auditorium &room, SeatStack &undo) {
    room.showSeats();

    char rowChar;
    int col;

    cout << "Enter Row (A-E): ";
    cin >> rowChar;
    cout << "Enter Column (1-10): ";
    if (!(cin >> col)) {
        clearInput();
        cout << "Invalid column!" << endl;
        return;
    }

    int row = toupper(rowChar) - 'A';
    if (room.bookSeat(row, col - 1)) {
        undo.push(row, col - 1);
    }
}

void undoSeat(Auditorium &room, SeatStack &undo) {
    int r, c;
    if (undo.pop(r, c)) {
        room.cancelSeat(r, c);
    }
}

void checkout(MovieList &movies, SeatStack &undo, Ticket &ticket, UserAccount &user, BookingCSV &csv) {
    if (undo.isEmpty()) {
        cout << "\nYou haven't booked any seats yet." << endl;
        return;
    }

    if (movies.isEmpty()) {
        cout << "\nNo movies available. Ask an admin to add a movie first." << endl;
        return;
    }

    // Make sure the customer is signed in before paying
    if (!user.isLoggedIn()) {
        cout << "\nYou need an account (18+) to finish checkout." << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "0. Cancel" << endl;
        cout << "Choose an option: ";

        int authOpt;
        if (!(cin >> authOpt)) {
            clearInput();
            cout << "Invalid choice. Checkout cancelled." << endl;
            return;
        }

        if (authOpt == 1) {
            if (!promptLogin(user)) return;
        } else if (authOpt == 2) {
            if (!promptRegister(user)) return;
        } else {
            cout << "Checkout cancelled." << endl;
            return;
        }
    }

    movies.showMovies();

    int movieNum;
    cout << "Select movie number: ";
    if (!(cin >> movieNum)) {
        clearInput();
        cout << "Invalid movie number!" << endl;
        return;
    }

    MovieNode* selected = movies.getMovie(movieNum);
    if (selected == nullptr) {
        cout << "Movie not found!" << endl;
        return;
    }

    string showTimes[4] = {"1:00 PM", "4:00 PM", "7:00 PM", "9:30 PM"};
    cout << "\n_____ Available ShowTimes _____\n" << endl;
    for (int i = 0; i < 4; i++) {
        cout << i + 1 << ". " << showTimes[i] << endl;
    }

    int timeOpt;
    cout << "Choose a ShowTime (1-4): ";
    while (!(cin >> timeOpt) || timeOpt < 1 || timeOpt > 4) {
        clearInput();
        cout << "Invalid choice. Pick 1-4: ";
    }

    string chosenTime = showTimes[timeOpt - 1];
    int seatCount = undo.count();
    string seatList = undo.getFormattedSeats();
    double total = selected->price * seatCount;

    cout << "\n_____ Checkout Summary _____" << endl;
    cout << "Customer : " << user.current->fullName << " (" << user.current->email << ")" << endl;
    cout << "Movie    : " << selected->title << endl;
    cout << "ShowTime : " << chosenTime << endl;
    cout << "Seats    : " << seatList << " (" << seatCount << " ticket(s))" << endl;
    cout << "Total    : $" << fixed << setprecision(2) << total << endl;
    cout << "____________________________" << endl;

    char confirm;
    cout << "Confirm payment? (Y/N): ";
    cin >> confirm;
    if (toupper(confirm) != 'Y') {
        cout << "Checkout cancelled. Your seats are still held." << endl;
        return;
    }

    string bookID = csv.saveBooking(
        user.current->fullName,
        user.current->email,
        user.current->phone,
        user.current->age,
        selected->title,
        chosenTime,
        seatList,
        total
    );

    if (bookID.empty()) {
        cout << "Could not save booking. Please try again." << endl;
        return;
    }

    ticket.printReceipt(bookID, user.current->fullName, selected->title, selected->price, selected->duration, chosenTime, seatList, seatCount);
    cout << "Booking saved! ID: " << bookID << endl;

    string record = ticket.makeRecord(bookID, selected->title, selected->price, chosenTime, seatList, seatCount);
    user.addHistory(record);
    undo.clear();
}

void accountMenu(UserAccount &user) {
    int opt = 0;

    while (opt != 5) {
        cout << "\n_____ User Account _____" << endl;
        if (user.isLoggedIn()) {
            cout << "Signed in as: " << user.current->fullName << " (@" << user.current->username << ")" << endl;
        }

        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. View Profile & Booking History" << endl;
        cout << "4. Logout" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Choose an option: ";

        if (!(cin >> opt)) {
            clearInput();
            cout << "Invalid choice. Enter 1-5." << endl;
            continue;
        }

        if (opt == 1) {
            if (user.isLoggedIn()) {
                cout << "Already signed in as " << user.current->fullName << ". Logout first to register." << endl;
            } else {
                promptRegister(user);
            }
        } else if (opt == 2) {
            if (user.isLoggedIn()) {
                cout << "Already signed in as " << user.current->fullName << ". Logout first to switch accounts." << endl;
            } else {
                promptLogin(user);
            }
        } else if (opt == 3) {
            user.showProfile();
        } else if (opt == 4) {
            user.logout();
        } else if (opt == 5) {
            cout << "Back to main menu..." << endl;
        } else {
            cout << "Invalid choice. Enter 1-5." << endl;
        }
    }
}

void adminMenu(Admin &admin, MovieList &movies, Auditorium &room, SeatStack &undo, UserAccount &user, BookingReport &report) {
    if (!admin.isLoggedIn()) {
        cout << "\n_____ Admin Access _____" << endl;
        cout << "1. Admin Login" << endl;
        cout << "2. Register New Admin" << endl;
        cout << "0. Back to Main Menu" << endl;
        cout << "Choose an option: ";

        int accessOpt;
        if (!(cin >> accessOpt)) {
            clearInput();
            cout << "Invalid choice." << endl;
            return;
        }

        if (accessOpt == 1) {
            string username, password;
            cout << "\n_____ Admin Login _____" << endl;
            cout << "Username: ";
            cin >> username;
            cout << "Password: ";
            cin >> password;

            if (!admin.login(username, password)) {
                return;
            }
        } else if (accessOpt == 2) {
            cout << "\n_____ Register Admin _____" << endl;
            if (!admin.addAdmin(true)) {
                return;
            }
        } else {
            return;
        }
    }

    int opt = 0;
    while (opt != 13) {
        cout << "\n_____ ADMIN PANEL (" << admin.getCurrentAdmin() << ") _____" << endl;
        cout << "1. Show All Movies" << endl;
        cout << "2. Add a New Movie" << endl;
        cout << "3. Edit a Movie" << endl;
        cout << "4. Delete a Movie" << endl;
        cout << "5. Seat Map & Summary" << endl;
        cout << "6. Reset All Seats" << endl;
        cout << "7. View All Users" << endl;
        cout << "8. View All Bookings" << endl;
        cout << "9. Search Booking by ID" << endl;
        cout << "10. Sales Summary" << endl;
        cout << "11. Add New Admin" << endl;
        cout << "12. Change Admin Password" << endl;
        cout << "13. Logout & Back to Main Menu" << endl;
        cout << "Choose an option: ";

        if (!(cin >> opt)) {
            clearInput();
            cout << "Invalid choice. Enter 1-13." << endl;
            continue;
        }

        switch (opt) {
            case 1:
                movies.showMovies();
                break;
            case 2:
                admin.addMovie(movies);
                break;
            case 3:
                admin.editMovie(movies);
                break;
            case 4:
                admin.deleteMovie(movies);
                break;
            case 5:
                admin.showSeatSummary(room);
                break;
            case 6:
                admin.resetAuditorium(room, undo);
                break;
            case 7:
                admin.viewAllUsers(user);
                break;
            case 8:
                report.showAllBookings();
                break;
            case 9: {
                string bookID;
                cout << "Enter Booking ID (e.g. ID1001): ";
                cin >> bookID;
                report.searchBookingByID(bookID);
                break;
            }
            case 10:
                report.showRevenueSummary();
                break;
            case 11:
                admin.addAdmin();
                break;
            case 12:
                admin.changePassword();
                break;
            case 13:
                admin.logout();
                cout << "Back to main menu..." << endl;
                break;
            default:
                cout << "Invalid choice. Enter 1-13." << endl;
                break;
        }
    }
}

int main() {
    MovieList movies;
    Auditorium room;
    SeatStack undo;
    Ticket ticket;
    UserAccount user;
    BookingCSV csv;
    Admin admin;
    BookingReport report;

    int choice = 0;

    while (choice != 7) {
        cout << "\n_____ CINEBOOK MENU _____" << endl;
        if (user.isLoggedIn()) {
            cout << "User: " << user.current->fullName << endl;
        }
        cout << endl;
        cout << "1. User Account" << endl;
        cout << "2. Show All Movies" << endl;
        cout << "3. Book a Seat" << endl;
        cout << "4. Undo the Last Seat" << endl;
        cout << "5. Checkout & Ticket" << endl;
        cout << "6. Admin Panel" << endl;
        cout << "7. Exit" << endl;
        cout << "\nChoose an option: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "Please enter a number from 1 to 7." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                accountMenu(user);
                break;
            case 2:
                movies.showMovies();
                break;
            case 3:
                bookSeat(room, undo);
                break;
            case 4:
                undoSeat(room, undo);
                break;
            case 5:
                checkout(movies, undo, ticket, user, csv);
                break;
            case 6:
                adminMenu(admin, movies, room, undo, user, report);
                break;
            case 7:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Try again." << endl;
                break;
        }
    }

    return 0;
}
