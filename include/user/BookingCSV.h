#ifndef BOOKING_CSV_H
#define BOOKING_CSV_H
#include<string>
using namespace std;

class BookingCSV{
    string fileName;
    int nextIDCounter;

    string getCurrentDate();
    void initCounter();

    public:
        BookingCSV(string fileName = "data/bookings.csv");
        string saveBooking(string name, string email, string phone, int age, string movie, string showTime, string seats, double payment);
};

#endif