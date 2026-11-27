#ifndef MOVIE_H
#define MOVIE_H
#include <string>
using namespace std;

class MovieNode {
public:
    string title;
    double price;
    int duration;
    MovieNode* next;

    MovieNode(string t, double p, int d);
};

class MovieList {
public:
    MovieNode* head;

    MovieList();
    ~MovieList(); //destructor:  It runs automatically when a MovieList object is destroyed.

    void addMovie(string title, double price, int duration);
    void showMovies();
    MovieNode* getMovie(int movieNum); //get info of movie.
    bool isEmpty();
};

#endif
