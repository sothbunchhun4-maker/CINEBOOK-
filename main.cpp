#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include "BookingCSV.h"
#include "Movie.h"
#include "Auditorium.h"
#include "SeatStack.h"
#include "Ticket.h"
#include "UserAccount.h"
#include <cctype>

using namespace std;

bool readInt(int &value) {
    if (cin >> value) {
        return true;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

bool readDouble(double &value) {
    if (cin >> value) {
        return true;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return false;
}

bool registerPrompt(UserAccount &user) {
    int age;
    string name, phone, username, password, email;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Full Name: ";
    getline(cin, name);

    cout << "Enter Age: ";
    while (!readInt(age)) {
        cout << "Invalid age. Please enter a number: ";
    }

    cout << "Enter Email: ";
    cin >> email;
    cout << "Enter Phone: ";
    cin >> phone;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;

    return user.registerUser(username, password, name, email, phone, age);
}

bool loginPrompt(UserAccount &user) {
    string username, password;
    cout << "Enter Username: ";
    cin >> username;
    cout << "Enter Password: ";
    cin >> password;
    return user.login(username, password);
}

void addMovieMenu(MovieList &movies) {
    string title;
    double price;
    int duration;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter movie title: ";
    getline(cin, title);

    cout << "Enter ticket price: ";
    while (!readDouble(price) || price < 0) {
        cout << "Invalid price. Please enter a non-negative number: ";
    }

    cout << "Enter duration (mins): ";
    while (!readInt(duration) || duration <= 0) {
        cout << "Invalid duration. Please enter a positive number: ";
    }

    movies.addMovie(title, price, duration);
    cout << "Movie added successfully!" << endl;
}

void bookSeatMenu(Auditorium &room, SeatStack &undo) {
    room.showSeats();
    int c;
    char r;
    cout << "Enter Row (A-E): ";
    cin >> r;
    cout << "Enter Column (1-10): ";
    if (!readInt(c)) {
        cout << "Invalid column!" << endl;
        return;
    }

    r = toupper(static_cast<unsigned char>(r)); //to upper letter.

    int R = r - 'A';
    if (room.bookSeat(R, c - 1)) {
        undo.push(R, c - 1);
    }
}

void undoSeatMenu(Auditorium &room, SeatStack &undo) {
    int r, c;
    if (undo.pop(r, c)) {
        room.cancelSeat(r, c);
    }
}

void checkoutMenu(MovieList &movies, SeatStack &undo, Ticket &ticket, UserAccount &user, BookingCSV &csv) {
    if (undo.isEmpty()) {
        cout << endl;
        cout << "You haven't booked any seats yet!" << endl;
        return;
    }

    if (movies.isEmpty()) {
        cout << endl;
        cout << "No movies available! Please add a movie first." << endl;
        return;
    }

    if (!user.isLoggedIn()) {
        cout << endl;
        cout << "Please log in or register (age 18+) to complete checkout." << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "0. Cancel Checkout" << endl;
        cout << "Choose an option: ";

        int authChoice;
        if (!readInt(authChoice)) {
            cout << "Invalid choice. Checkout cancelled." << endl;
            return;
        }

        if (authChoice == 1) {
            if (!loginPrompt(user)) {
                return;
            }
        } else if (authChoice == 2) {
            if (!registerPrompt(user)) {
                return;
            }
        } else {
            cout << "Checkout cancelled." << endl;
            return;
        }
    }

    movies.showMovies();

    int movieNum;
    cout << "Enter the movie number to checkout: ";
    if (!readInt(movieNum)) {
        cout << "Invalid movie number!" << endl;
        return;
    }

    MovieNode* selected = movies.getMovie(movieNum); //check whether we contain movies or not.

    if (selected == nullptr) {
        cout << "Invalid movie number!" << endl;
        return;
    }

    string times[4] = {"1:00 PM", "4:00 PM", "7:00 PM", "9:30 PM"};
    cout << endl;
    cout << "_____ Available ShowTimes _____" << endl;

    for (int i = 0; i < 4; i++) {
        cout << i + 1 << ". " << times[i] << endl;
    }

    int timeChoice;
    cout << "Choose a ShowTime (1-4): ";
    while (!readInt(timeChoice) || timeChoice < 1 || timeChoice > 4) {
        cout << "Invalid. Please enter 1-4: ";
    }

    string selectedTime = times[timeChoice - 1];
    int totalSeats = undo.count();
    string seatList = undo.getFormattedSeats();
    double totalPayment = selected->price * totalSeats;

    cout << endl;
    cout << "_____ Checkout Summary _____" << endl;
    cout << "Customer : " << user.current->fullName << " (" << user.current->email << ")" << endl;
    cout << "Movie    : " << selected->title << endl;
    cout << "ShowTime : " << selectedTime << endl;
    cout << "Seats    : " << seatList << " (" << totalSeats << " ticket(s))" << endl;
    cout << "Total    : $" << fixed << setprecision(2) << totalPayment << endl;
    cout << "____________________________" << endl;

    char confirm;
    cout << "Confirm payment? (Y/N): ";
    cin >> confirm;
    if (toupper(static_cast<unsigned char>(confirm)) != 'Y') {
        cout << "Checkout cancelled. Your seats are still reserved." << endl;
        return;
    }

    string bookID = csv.saveBooking(
        user.current->fullName,
        user.current->email,
        user.current->phone,
        user.current->age,
        selected->title,
        selectedTime,
        seatList,
        totalPayment
    );

    if (bookID.empty()) {
        cout << "Failed to save booking! Please try again." << endl;
        return;
    }

    ticket.printReceipt(bookID, user.current->fullName, selected->title, selected->price, selected->duration, selectedTime, seatList, totalSeats);
    cout << "Booking saved to CSV! Booking ID: " << bookID << endl;

    string record = ticket.makeRecord(bookID, selected->title, selected->price, selectedTime, seatList, totalSeats);
    user.addHistory(record);

    undo.clear();
}

void userAccountMenu(UserAccount &user) {
    int userChoice = 0;
    while (userChoice != 5) {
        cout << endl;
        cout << "_____ User Account _____" << endl;

        if (user.isLoggedIn()) {
            cout << "Logged in as: " << user.current->fullName << " (@" << user.current->username << ")" << endl;
        }

        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. View Profile & Booking History" << endl;
        cout << "4. Logout" << endl;
        cout << "5. Back to Main Menu" << endl;
        cout << "Choose an option: ";

        if (!readInt(userChoice)) {
            cout << "Invalid choice. Please enter 1-5." << endl;
            continue;
        }

        if (userChoice == 1) {
            if (user.isLoggedIn()) {
                cout << "You are already logged in as " << user.current->fullName << ". Please logout first to register a new account." << endl;
            } else {
                registerPrompt(user);
            }
        } else if (userChoice == 2) {
            if (user.isLoggedIn()) {
                cout << "You are already logged in as " << user.current->fullName << ". Please logout first to switch accounts." << endl;
            } else {
                loginPrompt(user);
            }
        } else if (userChoice == 3) {
            user.showProfile();
        } else if (userChoice == 4) {
            user.logout();
        } else if (userChoice == 5) {
            cout << "Returning to Main Menu..." << endl;
        } else {
            cout << "Invalid choice. Please enter 1-5." << endl;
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

    int choice = 0;

    while (choice != 7) {
        cout << endl;
        cout << "_____ CINEBOOK MENU _____" << endl;
        if (user.isLoggedIn()) {
            cout << "User: " << user.current->fullName << endl;
        }
        cout << endl;
        cout << "1. Show All Movies" << endl;
        cout << "2. Add a New Movie" << endl;
        cout << "3. Book a Seat" << endl;
        cout << "4. Undo the Last Seat" << endl;
        cout << "5. Checkout & Ticket" << endl;
        cout << "6. User Account" << endl;
        cout << "7. Exit" << endl;
        cout << endl;
        cout << "Choose an option: ";

        if (!readInt(choice)) {
            cout << "Invalid input. Please enter a number 1-7." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                movies.showMovies();
                break;
            case 2:
                addMovieMenu(movies);
                break;
            case 3:
                bookSeatMenu(room, undo);
                break;
            case 4:
                undoSeatMenu(room, undo);
                break;
            case 5:
                checkoutMenu(movies, undo, ticket, user, csv);
                break;
            case 6:
                userAccountMenu(user);
                break;
            case 7:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
                break;
        }
    }
}
