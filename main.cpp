#include <iostream>
#include <string>
#include "BookingCSV.h"
#include "Movie.h"
#include "Auditorium.h"
#include "SeatStack.h"
#include "Ticket.h"
#include "UserAccount.h"
#include <cctype>

using namespace std;

void addMovieMenu(MovieList &movies) {
    string title;
    double price;
    int duration;
 
    cout<<"Enter movie title: ";getline(cin, title);
    cout<<"Enter ticket price: ";cin>>price;

    while(price < 0){
        cout<<"Price cannot be negative. Please enter again: ";cin>>price;
    }

    cout<<"Enter duration (mins): ";cin>>duration;

    movies.addMovie(title, price, duration);
    cout<<"Movie added successfully!"<<endl;
}

void bookSeatMenu(Auditorium &room, SeatStack &undo) {
    room.showSeats();
    int c;
    char r;
    cout<<"Enter Row (A-E): ";cin>>r;
    cout<<"Enter Column (1-10): ";cin>>c;

    r = toupper(r); //to upper letter.

    int R=r-'A';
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

void checkoutMenu(MovieList &movies, SeatStack &undo, Ticket &ticket, UserAccount &user , BookingCSV &csv){
    if (!user.isLoggedIn()){
        cout<<"Please log in or register (age > 18) before checking out!"<<endl;
        return;
    }

    if (undo.isEmpty()){
        cout<<endl;
        cout<<"You haven't booked any seats yet!"<<endl;
        return;
    }

    if (movies.isEmpty()){
        cout<<endl;
        cout<<"No movies available! Please add a movie first."<<endl;
        return;
    }

    movies.showMovies();

    int movieNum;
    cout<<"Enter the movie number to checkout: ";cin>>movieNum;

    MovieNode* selected = movies.getMovie(movieNum); //check whether we contain movies or not.

    if (selected == nullptr) {
        cout << "Invalid movie number!" << endl;
        return;
    }

    string times[4] = {"1:00 PM", "4:00 PM", "7:00 PM", "9:30 PM"};
    cout<<endl;
    cout<<"_____ Available ShowTimes _____"<<endl;

    for (int i = 0; i < 4; i++){
        cout<<i + 1<<". "<<times[i]<<endl;
    }

    int timeChoice;
    cout<<"Choose a ShowTime (1-4):";cin>>timeChoice;

    while (timeChoice < 1 || timeChoice > 4) {
        cout << "Invalid. Please enter 1-4: ";cin>>timeChoice;
    }

    string selectedTime = times[timeChoice - 1];
    int totalSeats = undo.count();

    ticket.printReceipt(selected->title, selected->price, selected->duration, selectedTime, totalSeats);

    // Save to booking history if user is logged in

    string seatList = undo.getFormattedSeats();
    double totalPayment = selected->price * totalSeats;

    string bookID = csv.saveBooking(
        user.current->fullName,
        user.current->email,
        user.current->phone,
        user.current->age,
        seatList,
        totalPayment
    );

    if (!bookID.empty()) {
        cout << "Booking saved to CSV! Booking ID: " << bookID << endl;
    }

    string record = ticket.makeRecord(selected->title, selected->price, selectedTime, totalSeats);
    user.addHistory(record);

    undo.clear();
}

void userAccountMenu(UserAccount &user){

    int userChoice = 0;
    while(userChoice != 5){

        cout<<endl;
        cout<<"_____ User Account _____"<<endl;

        if (user.isLoggedIn()) {
            cout<<"Logged in as: "<<user.current->fullName<<endl;
        }

        cout<<"1. Register"<<endl;
        cout<<"2. Login"<<endl;
        cout<<"3. View Profile & Booking History"<<endl;
        cout<<"4. Logout"<<endl;
        cout<<"5. Back to Main Menu"<<endl;
        cout<<"Choose an option: ";cin>>userChoice;

        if(userChoice == 1){

            int age;
            string name, phone, username, password ,email;
            cin.ignore();
            cout<<"Enter Full Name: ";getline(cin, name);
            cout<<"Enter Age:";cin>>age;
            cout<<"Enter email:";cin>>email;
            cout<<"Enter Phone: ";cin>>phone;
            cout<<"Enter Username: ";cin>>username;
            cout<<"Enter Password: ";cin>>password;
            user.registerUser(username, password, name , email , phone , age);

        }else if(userChoice == 2){
            string username, password;
            cout << "Enter Username: ";cin>>username;
            cout << "Enter Password: ";cin>>password;
            user.login(username, password);
        }else if (userChoice == 3){
            user.showProfile();
        }else if (userChoice == 4){
            user.logout();
        }else if (userChoice == 5){
            cout<<"Returning to Main Menu..." << endl;
        }else{
            cout << "Invalid choice. Please enter 1-5." << endl;
        }
    }
}

int main(){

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
        cout<<endl;
        cout<<"1. Show All Movies" << endl;
        cout<<"2. Add a New Movie" << endl;
        cout<<"3. Book a Seat" << endl;
        cout<<"4. Undo the Last Seat" << endl;
        cout<<"5. Checkout & Ticket" << endl;
        cout<<"6. User Account" << endl;
        cout<<"7. Exit" << endl;
        cout<<endl;
        cout<<"Choose an option: ";cin >> choice;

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
                checkoutMenu(movies, undo, ticket, user , csv);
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
