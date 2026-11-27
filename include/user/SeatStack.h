#ifndef SEAT_STACK_H
#define SEAT_STACK_H

#include <string>
using namespace std;

class SeatStack {
public:
    int row[50];
    int col[50];
    int top;
    SeatStack();
    
    void push(int r, int c);
    bool pop(int &r, int &c);
    bool isEmpty();
    int count();
    void clear();
    string getFormattedSeats();
};

#endif
