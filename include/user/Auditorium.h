#ifndef AUDITORIUM_H
#define AUDITORIUM_H

class Auditorium{
public:
    char seats[5][10];

    Auditorium(); // constructor

    void showSeats();
    bool bookSeat(int r, int c);
    void cancelSeat(int r, int c);
    void resetSeats();
    int countBookedSeats();
};

#endif
