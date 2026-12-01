#ifndef MOVIE_DATA_H
#define MOVIE_DATA_H

#include <string>
#include <vector>

struct Movie {
    int id;
    std::string title;
    std::string genres;
    double ratingSum = 0.0;
    int ratingCount = 0;

    double averageRating() const {
        return ratingCount > 0
            ? ratingSum / ratingCount : 0.0;
    }
};

std::vector<Movie> loadMovies(
    const std::string& moviesFile,
    const std::string& ratingsFile
);

#endif
