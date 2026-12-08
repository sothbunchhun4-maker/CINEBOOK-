#include "Ticket.h"
#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;

void Ticket::printReceipt(string bookID, string customerName, string title, double price, int duration, string showTime, string seats, int totalSeats) {
    double totalPrice = price * totalSeats;

    cout << endl;
    cout << "_____ CINEBOOK TICKET _____" << endl;
    cout << endl;
    cout << "Booking  : " << bookID << endl;
    cout << "Customer : " << customerName << endl;
    cout << "Movie    : " << title << endl;
    cout << "Duration : " << duration << " mins" << endl;
    cout << "ShowTime : " << showTime << endl;
    cout << "Seats    : " << seats << " (" << totalSeats << ")" << endl;
    cout << "Total    : $" << fixed << setprecision(2) << totalPrice << endl;
    cout << "___________________________" << endl;
    cout << endl;
    cout << "_____ Thank You! Enjoy _____" << endl;
}

string Ticket::makeRecord(string bookID, string title, double price, string showTime, string seats, int totalSeats) {
    double totalPrice = price * totalSeats;
    stringstream ss;
    ss << fixed << setprecision(2) << totalPrice;
    return "[" + bookID + "] " + title + " | " + showTime + " | Seats: " + seats + " (" + to_string(totalSeats) + ") | $" + ss.str();
}
