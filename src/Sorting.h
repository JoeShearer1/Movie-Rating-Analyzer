#ifndef SORTING_H
#define SORTING_H

#include "MovieData.h"

bool compareMovies(const Movie& a, const Movie& b);

void mergeSort(std::vector<Movie>& movies);
void quickSort(std::vector<Movie>& movies);

#endif
