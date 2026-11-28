#include "BookingCSV.h"
#include <fstream> //for iofile
#include <iostream> 
#include <iomanip> //for setw(n) : set width n space;
#include <sstream> //for stringstream
#include <ctime> //for time
using namespace std;

static string quoteCSV(const string& value) {
    string escaped;
    for (char ch : value) {
        if (ch == '"') {
            escaped += "\"\"";
        } else if (ch != '\r' && ch != '\n') {
            escaped += ch;
        }
    }
    return "\"" + escaped + "\"";
}

BookingCSV::BookingCSV(string file){
    fileName = file;
    nextIDCounter = 1001;
    initCounter();
}

void BookingCSV::initCounter(){

    ifstream file(fileName);

    if(!file.is_open()){
        return;
    }

    string lines;
    int lineCount = 0;
    while(getline(file, lines)){
        if(!lines.empty()){
            lineCount++;
        }
    }

    file.close();

    if(lineCount > 1){
        nextIDCounter += (lineCount - 1); //skip header row.
    }

}

string BookingCSV::getCurrentDate(){
    time_t now = time(0); //C++ library, Gets the current time from your computer as a raw number
    tm* ltm = localtime(&now);

    // Converts that massive number of seconds into a structured calendar object (tm) adjusted to
    // your local timezone, breaking it into separate variables for year, month, and day.

    stringstream ss; //Creates an invisible text builder in memory.
    //cout that writes into a string variable instead of printing to the console screen.

    ss << (1900 + ltm->tm_year) << "-" << setw(2) << setfill('0') << 
    (1 + ltm->tm_mon) << "-" << setw(2) << setfill('0') << ltm->tm_mday;

    // Forces single-digit months or days to be 2 characters wide and pads
    // them with a leading 0 (so month 5 becomes 05 instead of 5, keeping every date neatly aligned as 2026-05-09).

    return ss.str(); //Extracts the finished text from ss and returns it as a standard C++ string.
}

string BookingCSV::saveBooking(string name, string email, string phone, int age, string movie, string showTime, string seats, double payment){
    bool needHeader = true;
    {
        ifstream checkFile(fileName);
        if (checkFile.is_open() && checkFile.peek() != ifstream::traits_type::eof()) {
            needHeader = false;
        }
    }

    ofstream outfile(fileName, ios::app);
    if(!outfile.is_open()){
        cout << "Error: could not open " << fileName << endl;
        return "";
    }

    if(needHeader){
        outfile << "BookID,Name,Email,Phone,Age,Movie,ShowTime,Seats,Payment,PaymentDate\n";
    }

    string bookID = "ID" + to_string(nextIDCounter++);
    string payDate = getCurrentDate();

    outfile << bookID << "," << quoteCSV(name) << ","
            << email << "," << phone << "," << age << ","
            << quoteCSV(movie) << "," << showTime << "," << seats << ","
            << fixed << setprecision(2) << payment << ","
            << payDate << "\n";
    
    outfile.close();
    return bookID;
}
