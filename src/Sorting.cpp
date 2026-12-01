#include "Sorting.h"
#include <utility>

// Shared comparison rules for both algorithms.
bool compareMovies(const Movie& a, const Movie& b) {
    if (a.averageRating() != b.averageRating())
        return a.averageRating() > b.averageRating();

    if (a.ratingCount != b.ratingCount)
        return a.ratingCount > b.ratingCount;

    return a.id < b.id;
}

// Merge two sorted sections.
static void merge(
    std::vector<Movie>& movies,
    std::vector<Movie>& temp,
    int left, int mid, int right
) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (!compareMovies(movies[j], movies[i]))
            temp[k++] = movies[i++];
        else
            temp[k++] = movies[j++];
    }

    while (i <= mid)
        temp[k++] = movies[i++];

    while (j <= right)
        temp[k++] = movies[j++];

    for (int index = left; index <= right; index++)
        movies[index] = temp[index];
}

// Recursively divide and merge the movie records.
static void mergeSortRecursive(
    std::vector<Movie>& movies,
    std::vector<Movie>& temp,
    int left, int right
) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSortRecursive(movies, temp, left, mid);
    mergeSortRecursive(movies, temp, mid + 1, right);

    merge(movies, temp, left, mid, right);
}

void mergeSort(std::vector<Movie>& movies) {
    if (movies.empty())
        return;

    std::vector<Movie> temp(movies.size());

    mergeSortRecursive(
        movies, temp, 0,
        static_cast<int>(movies.size()) - 1
    );
}

// Partition records around a middle-element pivot.
static void quickSortRecursive(
    std::vector<Movie>& movies,
    int left, int right
) {
    if (left >= right)
        return;

    int i = left;
    int j = right;

    Movie pivot = movies[left + (right - left) / 2];

    while (i <= j) {
        while (compareMovies(movies[i], pivot))
            i++;

        while (compareMovies(pivot, movies[j]))
            j--;

        if (i <= j) {
            std::swap(movies[i], movies[j]);
            i++;
            j--;
        }
    }

    if (left < j)
        quickSortRecursive(movies, left, j);

    if (i < right)
        quickSortRecursive(movies, i, right);
}

void quickSort(std::vector<Movie>& movies) {
    if (movies.empty())
        return;

    quickSortRecursive(
        movies, 0,
        static_cast<int>(movies.size()) - 1
    );
}
