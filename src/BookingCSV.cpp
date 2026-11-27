#include "BookingCSV.h"
#include <fstream> //for iofile
#include <iostream> 
#include <iomanip> //for setw(n) : set width n space;
#include <sstream> //for stringstream
#include <ctime> //for time
using namespace std;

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

    string lines = 0;
    int lineCount = 0;
    while(getline(file , lines)){
        if(!lines.empty()){
            lineCount++;
        }
    }

    file.close();

    if(lineCount > 1){
        nextIDCounter += (lineCount -1); //skip header row.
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

string BookingCSV::saveBooking(string name , string email , string phone , int age , string seats , double payment){
    ofstream outfile(fileName , ios::app);
    if(!outfile.is_open()){
        cout<<"Error: could not open"<<fileName<<endl;
    }

    if(outfile.tellp() == 0){ //// If cursor position is 0, the file is brand new or empty. Ex: zero line on terminal.
        outfile<<"BookID,Name,Email,Phone,Age,Seats,Payment,PaymentDate\n";
    }

    string bookID = "ID" + to_string(nextIDCounter);
    string payDate = getCurrentDate();

    outfile << bookID << "," <<name<<
    "\"," << email <<"," << phone<<
    "," << age << "," << seats << "," <<
    fixed << setprecision(2) << payment << // setprecision : set n precision.
    "," << payDate << "\n";
    
    outfile.close();
    return bookID;
}