#include "MovieData.h"
#include <fstream>
#include <unordered_map>
#include <stdexcept>

// Parse CSV fields, including quoted movie titles.
static std::vector<std::string> parseCSV(
    const std::string& line
) {
    std::vector<std::string> fields;
    std::string field;
    bool quoted = false;

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];

        if (c == '"') {
            if (quoted && i + 1 < line.size()
                && line[i + 1] == '"') {
                field += '"';
                i++;
            } else {
                quoted = !quoted;
            }
        } else if (c == ',' && !quoted) {
            fields.push_back(field);
            field.clear();
        } else if (c != '\r') {
            field += c;
        }
    }

    fields.push_back(field);
    return fields;
}

std::vector<Movie> loadMovies(
    const std::string& moviesFile,
    const std::string& ratingsFile
) {
    std::vector<Movie> movies;
    std::unordered_map<int, size_t> movieIndex;

    std::ifstream movieInput(moviesFile);
    std::ifstream ratingInput(ratingsFile);

    if (!movieInput || !ratingInput) {
        throw std::runtime_error(
            "Unable to open dataset files."
        );
    }

    std::string line;

    // Skip the movies CSV header.
    std::getline(movieInput, line);

    // Load movie information.
    while (std::getline(movieInput, line)) {
        auto fields = parseCSV(line);

        if (fields.size() < 3)
            continue;

        Movie movie;
        movie.id = std::stoi(fields[0]);
        movie.title = fields[1];
        movie.genres = fields[2];

        movieIndex[movie.id] = movies.size();
        movies.push_back(movie);
    }

    // Skip the ratings CSV header.
    std::getline(ratingInput, line);

    // Accumulate ratings using the movie ID.
    while (std::getline(ratingInput, line)) {
        auto fields = parseCSV(line);

        if (fields.size() < 4)
            continue;

        int id = std::stoi(fields[1]);
        double rating = std::stod(fields[2]);

        auto it = movieIndex.find(id);

        if (it != movieIndex.end()) {
            Movie& movie = movies[it->second];
            movie.ratingSum += rating;
            movie.ratingCount++;
        }
    }

    return movies;
}
