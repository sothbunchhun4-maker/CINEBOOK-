#include "Auditorium.h"
#include <iostream>
using namespace std;

Auditorium::Auditorium() {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 10; c++) {
            seats[r][c] = 'O';
        }
    }
}

void Auditorium::showSeats() {
    cout<<endl;
    cout<<"     [SCREEN]     "<<endl;
    cout<<endl;
    cout<<"  1 2 3 4 5 6 7 8 9 10"<<endl;
    for (int r = 0; r < 5; r++) {
        cout<<(char)('A' + r)<< " ";
        for (int c = 0; c < 10; c++) {
            cout<<seats[r][c]<< " ";
        }
        cout<<endl;
    }
    cout << "( O = Available, X = Taken )" << endl;
}

bool Auditorium::bookSeat(int r, int c) {
    if (r < 0 || r >= 5 || c < 0 || c >= 10) {
        cout << "Invalid seat!" << endl;
        return false;
    }
    if (seats[r][c] == 'X') {
        cout << "Sorry, that seat is already taken!" << endl;
        return false;
    }

    seats[r][c] = 'X';
    cout << "Seat [" << (char)('A' + r) << "][" << c + 1 << "] booked!" << endl;
    return true;
}

void Auditorium::cancelSeat(int r, int c) {
    if (r < 0 || r >= 5 || c < 0 || c >= 10) {
        return;
    }
    seats[r][c] = 'O';
    cout << "Undo success! Seat [" <<(char)('A'+r)<< "][" << c + 1 << "] is available again." << endl;
}

void Auditorium::resetSeats() {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 10; c++) {
            seats[r][c] = 'O';
        }
    }
}

int Auditorium::countBookedSeats() {
    int booked = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 10; c++) {
            if (seats[r][c] == 'X') {
                booked++;
            }
        }
    }
    return booked;
}
