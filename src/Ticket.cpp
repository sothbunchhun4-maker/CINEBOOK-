#include "Ticket.h"
#include <iostream>
using namespace std;

void Ticket::printReceipt(string title, double price, int duration, string showTime, int totalSeats) {
    double totalPrice = price * totalSeats;

    cout << endl;
    cout << "_____ CINEBOOK TICKET _____" << endl;
    cout << endl;
    cout << "Movie    : " << title << endl;
    cout << "Duration : " << duration << " mins" << endl;
    cout << "ShowTime : " << showTime << endl;
    cout << "Tickets  : " << totalSeats << endl;
    cout << "Total    : $" << totalPrice << endl;
    cout << "___________________________" << endl;
    cout << endl;
    cout << "_____ Thank You! Enjoy _____" << endl;
}

string Ticket::makeRecord(string title, double price, string showTime, int totalSeats) {
    double totalPrice = price * totalSeats;
    return title + " | " + showTime + " | " + to_string(totalSeats) + " seat(s) | $" + to_string(totalPrice);
}
