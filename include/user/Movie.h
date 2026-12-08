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
private:
    string fileName;
    void loadMovies();
    void saveMovies();

public:
    MovieNode* head;

    MovieList(string file = "data/movies.csv");
    ~MovieList(); //destructor:  It runs automatically when a MovieList object is destroyed.

    void addMovie(string title, double price, int duration);
    bool editMovie(int movieNum, string newTitle, double newPrice, int newDuration);
    bool deleteMovie(int movieNum);
    void showMovies();
    MovieNode* getMovie(int movieNum); //get info of movie.
    bool isEmpty();
};

#endif
