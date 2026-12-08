#include "Movie.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <filesystem>
using namespace std;

MovieNode::MovieNode(string t, double p, int d) {
    title = t;
    price = p;
    duration = d;
    next = nullptr;
}

MovieList::MovieList(string file) {
    fileName = file;
    head = nullptr;
    loadMovies();
}

MovieList::~MovieList() {
    MovieNode* temp = head;
    while (temp != nullptr) {
        MovieNode* nextMovie = temp->next;
        delete temp;
        temp = nextMovie;
    }
}

void MovieList::loadMovies() {
    ifstream file(fileName);
    if (!file.is_open()) {
        // Create an empty movies.csv with a header so it's ready to use
        saveMovies();
        return;
    }

    string line;
    getline(file, line); // skip header row

    MovieNode* tail = nullptr;
    while (getline(file, line)) {
        if (line.empty()) continue;
        if (line.back() == '\r') line.pop_back();

        // Split from the right so titles containing commas still parse cleanly
        size_t lastComma = line.rfind(',');
        if (lastComma == string::npos) continue;

        size_t prevComma = line.rfind(',', lastComma - 1);
        if (prevComma == string::npos) continue;

        string title = line.substr(0, prevComma);
        string priceStr = line.substr(prevComma + 1, lastComma - prevComma - 1);
        string durStr = line.substr(lastComma + 1);

        if (title.empty()) continue;

        double price = 0.0;
        int duration = 0;
        try {
            price = stod(priceStr);
            duration = stoi(durStr);
        } catch (...) {
            continue;
        }

        MovieNode* loaded = new MovieNode(title, price, duration);
        if (head == nullptr) {
            head = loaded;
            tail = loaded;
        } else {
            tail->next = loaded;
            tail = loaded;
        }
    }

    file.close();
}

void MovieList::saveMovies() {
    filesystem::path p(fileName);
    if (p.has_parent_path()) {
        filesystem::create_directories(p.parent_path());
    }

    ofstream outfile(fileName);
    if (!outfile.is_open()) {
        cout << "Error: could not save movies to " << fileName << endl;
        return;
    }

    outfile << "Title,Price,Duration\n";

    MovieNode* temp = head;
    while (temp != nullptr) {
        outfile << temp->title << ","
                << fixed << setprecision(2) << temp->price << ","
                << temp->duration << "\n";
        temp = temp->next;
    }

    outfile.close();
}

void MovieList::addMovie(string title, double price, int duration) {
    MovieNode* newMovie = new MovieNode(title, price, duration);

    if (head == nullptr) {
        head = newMovie;
    } else {
        MovieNode* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newMovie;
    }

    saveMovies();
}

void MovieList::showMovies() {
    cout << endl;
    cout << "_____ Movies _____" << endl;

    if (head == nullptr) {
        cout << endl;
        cout << "No movies available." << endl;
        cout << endl;
        return;
    }

    cout << endl;
    MovieNode* temp = head;
    int count = 1;

    while (temp != nullptr) {
        cout << count << ". " << temp->title << " ($" << fixed << setprecision(2) << temp->price << ") - "
             << temp->duration << " mins" << endl;
        temp = temp->next;
        count++;
    }
}

MovieNode* MovieList::getMovie(int movieNum) {
    MovieNode* temp = head;
    int count = 1;
    while (temp != nullptr) {
        if (count == movieNum) {
            return temp;
        }
        temp = temp->next;
        count++;
    }
    return nullptr;
}

bool MovieList::editMovie(int movieNum, string newTitle, double newPrice, int newDuration) {
    MovieNode* target = getMovie(movieNum);
    if (target == nullptr) {
        return false;
    }

    target->title = newTitle;
    target->price = newPrice;
    target->duration = newDuration;
    saveMovies();
    return true;
}

bool MovieList::deleteMovie(int movieNum) {
    if (head == nullptr || movieNum < 1) {
        return false;
    }

    // Special case: removing the first movie in the list
    if (movieNum == 1) {
        MovieNode* toDelete = head;
        head = head->next;
        delete toDelete;
        saveMovies();
        return true;
    }

    MovieNode* prev = head;
    int count = 1;
    while (prev->next != nullptr && count < movieNum - 1) {
        prev = prev->next;
        count++;
    }

    if (prev->next == nullptr) {
        return false;
    }

    MovieNode* toDelete = prev->next;
    prev->next = toDelete->next;
    delete toDelete;
    saveMovies();
    return true;
}

bool MovieList::isEmpty() {
    return head == nullptr;
}
