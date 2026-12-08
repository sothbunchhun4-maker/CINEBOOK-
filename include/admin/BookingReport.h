#ifndef BOOKING_REPORT_H
#define BOOKING_REPORT_H

#include <string>
#include <vector>
using namespace std;

class BookingReport {
private:
    string fileName;

    // Splits one CSV row into columns while respecting quoted text
    vector<string> parseCSVLine(const string &line);

public:
    BookingReport(string file = "data/bookings.csv");

    void showAllBookings();
    void searchBookingByID(string targetID);
    void showRevenueSummary();
};

#endif
