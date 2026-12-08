#include "BookingReport.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>
using namespace std;

BookingReport::BookingReport(string file) {
    fileName = file;
}

vector<string> BookingReport::parseCSVLine(const string &line) {
    vector<string> fields;
    string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char ch = line[i];

        if (inQuotes) {
            if (ch == '"') {
                // Two quotes ("") inside a quoted field mean one literal quote
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    i++;
                } else {
                    inQuotes = false;
                }
            } else {
                current += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(current);
                current.clear();
            } else if (ch != '\r') {
                current += ch;
            }
        }
    }

    fields.push_back(current);
    return fields;
}

void BookingReport::showAllBookings() {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "\nNo bookings found yet." << endl;
        return;
    }

    string line;
    getline(file, line); // skip CSV header row

    cout << "\n_____ All Bookings _____" << endl;

    int count = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> cols = parseCSVLine(line);
        if (cols.size() < 10) continue;

        count++;
        cout << count << ". [" << cols[0] << "] "
             << cols[1] << " | " << cols[5]
             << " (" << cols[6] << ") | Seats: " << cols[7]
             << " | $" << cols[8] << " | " << cols[9] << endl;
    }

    if (count == 0) {
        cout << "No bookings recorded yet." << endl;
    }

    cout << "________________________" << endl;
    file.close();
}

void BookingReport::searchBookingByID(string targetID) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "\nNo bookings file found yet." << endl;
        return;
    }

    // Make lookup case-insensitive so "id1001" matches "ID1001"
    for (char &ch : targetID) {
        ch = toupper(ch);
    }

    string line;
    getline(file, line); // skip header

    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> cols = parseCSVLine(line);
        if (cols.size() < 10) continue;

        string id = cols[0];
        for (char &ch : id) {
            ch = toupper(ch);
        }

        if (id == targetID) {
            cout << "\n_____ Booking Details _____" << endl;
            cout << "Booking ID : " << cols[0] << endl;
            cout << "Customer   : " << cols[1] << " (Age " << cols[4] << ")" << endl;
            cout << "Email      : " << cols[2] << endl;
            cout << "Phone      : " << cols[3] << endl;
            cout << "Movie      : " << cols[5] << endl;
            cout << "ShowTime   : " << cols[6] << endl;
            cout << "Seats      : " << cols[7] << endl;
            cout << "Total Paid : $" << cols[8] << endl;
            cout << "Date       : " << cols[9] << endl;
            cout << "___________________________" << endl;
            file.close();
            return;
        }
    }

    cout << "Booking ID \"" << targetID << "\" was not found." << endl;
    file.close();
}

void BookingReport::showRevenueSummary() {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "\nNo bookings found yet. Total revenue: $0.00" << endl;
        return;
    }

    string line;
    getline(file, line); // skip header

    int totalBookings = 0;
    int totalTickets = 0;
    double totalRevenue = 0.0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        vector<string> cols = parseCSVLine(line);
        if (cols.size() < 10) continue;

        totalBookings++;

        // Seats are stored like "A1;A2;A3", so counting ';' + 1 gives ticket count
        if (!cols[7].empty()) {
            int seatsInRow = 1;
            for (char ch : cols[7]) {
                if (ch == ';') seatsInRow++;
            }
            totalTickets += seatsInRow;
        }

        try {
            totalRevenue += stod(cols[8]);
        } catch (...) {
            // Skip malformed payment values safely
        }
    }

    cout << "\n_____ Sales Summary _____" << endl;
    cout << "Total Bookings : " << totalBookings << endl;
    cout << "Tickets Sold   : " << totalTickets << endl;
    cout << "Total Revenue  : $" << fixed << setprecision(2) << totalRevenue << endl;
    cout << "_________________________" << endl;

    file.close();
}
