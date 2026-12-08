#include "Movie.h"
#include <iostream>
using namespace std;

MovieNode::MovieNode(string t, double p, int d) {
    title = t;
    price = p;
    duration = d;
    next = nullptr;
}

MovieList::MovieList() {
    head = nullptr;
}

MovieList::~MovieList() {
    MovieNode* temp = head;
    while (temp != nullptr) {
        MovieNode* nextMovie = temp->next;
        delete temp;
        temp = nextMovie;
    }
}

void MovieList::addMovie(string title, double price, int duration){
    MovieNode* newMovie = new MovieNode(title, price, duration);

    if (head == nullptr){
        head = newMovie;
    } else {
        MovieNode* temp = head;
        while (temp->next != nullptr){
            temp = temp->next;
        }
        temp->next = newMovie;
    }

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

    while (temp != nullptr){
        cout << count << ". " << temp->title << " ($" << temp->price << ") - "
             << temp->duration << " mins" << endl;
        temp = temp->next;
        count++;
    }
}

MovieNode* MovieList::getMovie(int movieNum){
    MovieNode* temp = head;
    int count = 1;
    while (temp != nullptr) {
        if (count == movieNum) {
            return temp;
        }
        temp = temp->next;
        count++;
    } //   • return temp; → Return the pointer to Interstellar so main.cpp can access selected->title, selected->price, and selected->duration.
    return nullptr;
}

bool MovieList::isEmpty() {
    return head == nullptr;
}
