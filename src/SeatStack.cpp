#include "SeatStack.h"
#include <iostream>
using namespace std;

SeatStack::SeatStack() {
    top = -1;
}

void SeatStack::push(int r, int c) {
    if (top < 49) {
        top++;
        row[top] = r;
        col[top] = c;
    }
}

bool SeatStack::pop(int &r, int &c) {
    if (top == -1){
        cout << "Nothing to undo." << endl;
        return false;
    }

    r = row[top];
    c = col[top];
    top--;
    
    return true;
}

bool SeatStack::isEmpty() {
    return top == -1;
}

int SeatStack::count() {
    return top + 1;
}

void SeatStack::clear() {
    top = -1;
}

string SeatStack::getFormattedSeats(){
    string list;
    for (int i = 0; i <= top; i++) {
        if (i > 0) {
            list += ";";
        }
        char letter = 'A' + row[i];
        list += string(1, letter) + to_string(col[i] + 1);
    }
    return list;
}
