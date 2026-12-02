#include "MovieData.h"
#include "Sorting.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <random>

using namespace std;

// Convert text to lowercase for searching.
string lowercase(string text) {
    for (char& c : text)
        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );

    return text;
}

// Min number of ratings for the two filters
const int LOW_MIN_RATINGS = 10;
const int HIGH_MIN_RATINGS = 50;

// checking if a movie fits a genre
bool hasGenre(const Movie& movie, const string& genre) {
    stringstream genres(movie.genres);
    string current;

    while (getline(genres, current, '|')) {
        if (lowercase(current) == genre)
            return true;
    }

    return false;
}

// Apply the min ratings filter
bool passesRatingFilter(const Movie& movie, int minRatings) {
    return movie.ratingCount >= minRatings;
}
// report which filter is active
void printFilterStatus(int minRatings) {
    cout << "Minimum ratings filter: ";
    
    if (minRatings == 0)
        cout << "OFF\n";
    else
        cout << minRatings << "+ ratings\n";
}

// Display a movie and its rating statistics.
void displayMovie(const Movie& movie) {
    cout << movie.title << '\n'
         << "  Genre: " << movie.genres << '\n'
         << "  Average: " << fixed << setprecision(2)
         << movie.averageRating()
         << " | Ratings: " << movie.ratingCount
         << "\n\n";
}

// Display the ten highest-rated movies.
void displayTopMovies(const vector<Movie>& movies, int minRatings) {
    cout << "\n=== TOP 10 MOVIES ===\n\n";

    int count = 0;

    for (const auto& movie : movies) {
        if (movie.ratingCount == 0
            || !passesRatingFilter(movie, minRatings))
            continue;

        cout << ++count << ". ";
        displayMovie(movie);

        if (count == 10)
            break;
    }
}

// Search for movies by partial title.
void searchMovies(const vector<Movie>& movies, int minRatings) {
    string query;

    cout << "Enter movie title: ";
    getline(cin, query);

    query = lowercase(query);

    if (query.empty())
        return;

    int count = 0;

    for (const auto& movie : movies) {
        if (!passesRatingFilter(movie, minRatings))
            continue;

        if (lowercase(movie.title).find(query)
            != string::npos) {
            displayMovie(movie);
            count++;
        }
    }

    cout << "Matches found: " << count << '\n';
}

// Filter movies by an exact genre.
void filterGenre(const vector<Movie>& movies, int minRatings) {
    string genre;

    cout << "Enter genre: ";
    getline(cin, genre);

    genre = lowercase(genre);

    if (genre.empty())
        return;

    int count = 0;

    for (const auto& movie : movies) {
        if (!passesRatingFilter(movie, minRatings))
            continue;

        if (hasGenre(movie, genre)) {
            if (count < 10)
                displayMovie(movie);
            
            count++;
        }
    }

    cout << "Total matches: " << count << '\n';

    if (count > 10)
        cout << "Showing first 10 ranked results.\n";
}

// show 5 random movies from a selected genre
void randomGenreMovies(const vector<Movie>& movies, int minRatings) {
    string genre;

    cout << "Enter genre: ";
    getline(cin, genre);

    genre = lowercase(genre);

    if (genre.empty())
        return;

// collect every movie in genre
    vector<const Movie*> matches;

    for (const auto& movie : movies) {
        if (passesRatingFilter(movie, minRatings)
            && hasGenre(movie, genre))
            matches.push_back(&movie);
    }

    if (matches.empty()) {
        cout << "No movies found for that genre.\n";
        return;
    }

// shuffle and keep the first 5
    static mt19937 rng(random_device{}());
    shuffle(matches.begin(), matches.end(), rng);

    size_t shown = min<size_t>(5, matches.size());

    cout << "\n=== " << shown << " RANDOM MOVIES ===\n\n";

    for (size_t i = 0; i < shown; i++) {
        cout << i + 1 << ". ";
        displayMovie(*matches[i]);
    }
    
    cout << "Total in genre: " << matches.size() << '\n';
}

// Measure sorting execution time in milliseconds.
double measureSort(vector<Movie>& movies,
                 void (*sortFunction)(vector<Movie>&)) {
    auto start = chrono::steady_clock::now();

    sortFunction(movies);

    auto end = chrono::steady_clock::now();

    return chrono::duration<double, milli>(
        end - start
    ).count();
}

// Compare algorithms using identical input data.
void comparePerformance(const vector<Movie>& movies) {
    cout << "\n=== PERFORMANCE COMPARISON ===\n\n";

    vector<size_t> sizes = {1000, 5000, movies.size()};

    for (size_t size : sizes) {
        if (size > movies.size())
            continue;

        double mergeTime = 0;
        double quickTime = 0;
        bool correct = true;

        // Average five trials for each algorithm.
        for (int trial = 0; trial < 5; trial++) {
            vector<Movie> m(
                movies.begin(), movies.begin() + size
            );

            vector<Movie> q = m;

            if (trial % 2 == 0) {
                mergeTime += measureSort(m, mergeSort);
                quickTime += measureSort(q, quickSort);
            } else {
                quickTime += measureSort(q, quickSort);
                mergeTime += measureSort(m, mergeSort);
            }

            correct = correct &&
                is_sorted(m.begin(), m.end(), compareMovies) &&
                is_sorted(q.begin(), q.end(), compareMovies);

            for (size_t i = 0; i < size; i++) {
                if (m[i].id != q[i].id)
                    correct = false;
            }
        }

        cout << fixed << setprecision(3)
             << "Dataset size: " << size << '\n'
             << "Merge Sort: " << mergeTime / 5 << " ms\n"
             << "Quick Sort: " << quickTime / 5 << " ms\n"
             << "Correct and identical rankings: "
             << (correct ? "YES" : "NO") << "\n\n";
    }
}

// Display overall dataset statistics.
void displayStatistics(const vector<Movie>& movies) {
    int totalRatings = 0;
    int ratedMovies = 0;
    double ratingSum = 0;

    for (const auto& movie : movies) {
        totalRatings += movie.ratingCount;
        ratingSum += movie.ratingSum;

        if (movie.ratingCount > 0)
            ratedMovies++;
    }

    cout << "\n=== DATASET STATISTICS ===\n"
         << "Total movies: " << movies.size() << '\n'
         << "Rated movies: " << ratedMovies << '\n'
         << "Total ratings: " << totalRatings << '\n'
         << "Overall average rating: "
         << fixed << setprecision(2)
         << (totalRatings > 0
             ? ratingSum / totalRatings : 0.0)
         << " / 5.00\n";
}

int main() {
    try {
        cout << "Loading MovieLens dataset...\n";

        const auto original = loadMovies(
            "data/movies.csv",
            "data/ratings.csv"
        );

        auto movies = original;

        mergeSort(movies);

        cout << original.size()
             << " movies successfully loaded!\n";

        string choice;
        int minRatings = 0;

        while (true) {
            cout << "\n================================\n"
                 << "     MOVIE RATING ANALYZER\n"
                 << "================================\n"
                 << "1. View Top-Rated Movies\n"
                 << "2. Search for a Movie\n"
                 << "3. Filter by Genre\n"
                 << "4. Run Merge Sort\n"
                 << "5. Run Quick Sort\n"
                 << "6. Compare Algorithm Performance\n"
                 << "7. View Dataset Statistics\n"
                 << "8. Toggle 10+ Ratings Filter ["
                 << (minRatings == LOW_MIN_RATINGS 
                    ? "ON" : "OFF") << "]\n"
                 << "9. Toggle 50+ Ratings Filter ["
                 << (minRatings == HIGH_MIN_RATINGS
                    ? "ON" : "OFF") << "]\n"
                 << "10. Random Movies from a Genre\n"
                 << "11. Exit\n"
                 << "================================\n"
                 << "Enter your choice: ";

            if (!getline(cin, choice))
                break;

            if (choice == "1") {
                displayTopMovies(movies, minRatings);
            } else if (choice == "2") {
                searchMovies(movies, minRatings);
            } else if (choice == "3") {
                filterGenre(movies, minRatings);
            } else if (choice == "4") {
                movies = original;

                cout << fixed << setprecision(3)
                     << "Merge Sort completed in "
                     << measureSort(movies, mergeSort)
                     << " ms\n";
            } else if (choice == "5") {
                movies = original;

                cout << fixed << setprecision(3)
                     << "Quick Sort completed in "
                     << measureSort(movies, quickSort)
                     << " ms\n";
            } else if (choice == "6") {
                comparePerformance(original);
            } else if (choice == "7") {
                displayStatistics(original);
            } else if (choice == "8") {
                minRatings = (minRatings == LOW_MIN_RATINGS)
                    ? 0 : LOW_MIN_RATINGS;

                printFilterStatus(minRatings);
            } else if (choice == "9") {
                minRatings = (minRatings == HIGH_MIN_RATINGS)
                    ? 0 : HIGH_MIN_RATINGS;

                printFilterStatus(minRatings);
            } else if (choice == "10") {
                randomGenreMovies(movies, minRatings);
            } else if (choice == "11") {
                cout << "Exiting Program\n";
                break;
            } else {
                cout << "Invalid choice. Try again.\n";
            }
        }

    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
