#include "BookingCSV.h"
#include <fstream> //for iofile
#include <iostream> 
#include <iomanip> //for setw(n) : set width n space;
#include <sstream> //for stringstream
#include <ctime> //for time
#include <filesystem>
using namespace std;

static string quoteCSV(const string& value){ //  With static, each .cpp file keeps its own private version, so they never collide.
    string escaped;
    for (char ch : value) {
        if (ch == '"') {
            escaped += "\"\"";
        } else if (ch != '\r' && ch != '\n') {
            escaped += ch;
        }
    }
    return "\"" + escaped + "\""; // "................."

    // "The ""Boss"""
    // ↑    │     │ ↑
    // │    │     │ └── Final single " = cell ENDS here
    // │    │     └── "" = a normal " inside the text
    // │    └── "" = a normal " inside the text
    // └── First single " = cell STARTS here

}

BookingCSV::BookingCSV(string file){
    fileName = file;
    nextIDCounter = 1001;
    initCounter();
}

void BookingCSV::initCounter(){

    ifstream file(fileName);

    if(!file.is_open()){
        filesystem::path p(fileName);
        if (p.has_parent_path()) {
            filesystem::create_directories(p.parent_path());
        }
        ofstream outfile(fileName);
        if (outfile.is_open()) {
            outfile << "BookID,Name,Email,Phone,Age,Movie,ShowTime,Seats,Payment,PaymentDate\n";
            outfile.close();
        }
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

    ss << (1900 + ltm->tm_year) << "-" << setw(2) << setfill('0') << //ltm->tm_year = 126
    (1 + ltm->tm_mon) << "-" << setw(2) << setfill('0') << ltm->tm_mday; //ltm->tm_mon = current month.,ltm->tm_mday = current day
    // 1 + ltm->tm_mon  Because C++ counts tm_mon starting from 0 instead of 1 (just like array indexes)
    // Forces single-digit months or days to be 2 characters wide and pads
    // them with a leading 0 (so month 5 becomes 05 instead of 5, keeping every date neatly aligned as 2026-05-09).

    return ss.str(); //Extracts the finished text from ss and returns it as a standard C++ string.
}

string BookingCSV::saveBooking(string name, string email, string phone, int age, string movie, string showTime, string seats, double payment){
    bool needHeader = true;
    {
        ifstream checkFile(fileName);
        if (checkFile.is_open() && checkFile.peek() != ifstream::traits_type::eof()) {
            needHeader = false; //!= ifstream::traits_type::eof() Means "the file is NOT empty" (it already has text inside).
        }
    }

    filesystem::path p(fileName);
    if (p.has_parent_path()) {
        filesystem::create_directories(p.parent_path());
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

    outfile<<bookID << "," << quoteCSV(name) << ","
           <<email << "," << phone << "," << age << ","
           <<quoteCSV(movie) << "," << showTime << "," << seats << ","
           <<fixed << setprecision(2) << payment << ","
           <<payDate << "\n";
       
    outfile.close();
    return bookID;
}
