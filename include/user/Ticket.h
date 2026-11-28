#ifndef TICKET_H
#define TICKET_H

#include <string>
using namespace std;

class Ticket {
public:
    void printReceipt(string bookID, string customerName, string title, double price, int duration, string showTime, string seats, int totalSeats);
    string makeRecord(string bookID, string title, double price, string showTime, string seats, int totalSeats);
};

#endif
