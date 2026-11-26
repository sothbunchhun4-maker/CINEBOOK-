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
    if (top == -1) {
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
