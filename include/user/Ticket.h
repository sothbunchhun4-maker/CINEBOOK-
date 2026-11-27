#ifndef TICKET_H
#define TICKET_H

#include <string>
using namespace std;

class Ticket {
public:
    void printReceipt(string title, double price, int duration, string showTime, int totalSeats);
    string makeRecord(string title, double price, string showTime, int totalSeats);
};

#endif
