# Movie Rating Analyzer

## COP3530 - Final Project
**Team Name:** Final Project6

### Team Members
- Joseph Shearer
- Benjamin Newman
- Matias Christensen

## Overview

The Movie Rating Analyzer is a C++ application that
processes the MovieLens dataset and compares the
performance of Merge Sort and Quick Sort when ranking
movies by their average ratings.

## Features

- Display the top 10 highest-rated movies
- Search movies by partial title
- Filter movies by genre
- Rank movies using Merge Sort
- Rank movies using Quick Sort
- Compare algorithm execution times
- Verify sorting correctness
- Display dataset statistics

## Dataset

The MovieLens Latest Small dataset contains:

- 9,742 movies
- 100,836 ratings
- 9,724 rated movies

Dataset source:
https://grouplens.org/datasets/movielens/latest/

Download and extract the dataset. Place movies.csv
and ratings.csv inside the data directory.

## Requirements

- C++14 or later
- GCC/G++ compiler
- Git (optional, for cloning)

## Compilation

Run the following command from the repository root:

```bash
g++ -std=c++14 -O2 -Wall -Wextra src/*.cpp -o MovieAnalyzer.exe
```

## Running the Program

```bash
./MovieAnalyzer.exe
```

Select an option from the interactive menu.

## Algorithms

### Merge Sort
- Average time: O(n log n)
- Worst-case time: O(n log n)
- Auxiliary space: O(n)

### Quick Sort
- Average time: O(n log n)
- Worst-case time: O(n^2)
- Average recursion space: O(log n)
- Worst-case recursion space: O(n)

Both algorithms rank movies by average rating,
then rating count, then movie ID.

## Benchmark Results

Average execution times across five trials:

| Movies | Merge Sort | Quick Sort |
|--------|------------|------------|
| 1,000  | 0.587 ms   | 0.187 ms   |
| 5,000  | 3.413 ms   | 1.030 ms   |
| 9,742  | 7.340 ms   | 2.101 ms   |

Both algorithms produced identical, correctly
sorted rankings at all three dataset sizes.

Execution times may vary depending on hardware.

## Project Structure

- src/MovieData.h - Movie structure and declarations
- src/MovieData.cpp - CSV loading and rating calculations
- src/Sorting.h - Sorting declarations
- src/Sorting.cpp - Merge Sort and Quick Sort
- src/main.cpp - Menu, searching, filtering and benchmarks
- data/ - MovieLens dataset files

## References

- GroupLens Research: https://grouplens.org/datasets/movielens/
- C++ Reference: https://en.cppreference.com/

## Alternative Dataset Download Links

If the original GroupLens website is unavailable:

- https://files.grouplens.org/datasets/movielens/ml-latest-small.zip
- https://glitchdata.com/datasets/grouplens-research/movielens-latest-small

Extract movies.csv and ratings.csv into the data folder.

## Quick Download (Windows)

No installation or compiler required.

[Download Movie Rating Analyzer v1.0](https://github.com/JoeShearer1/Movie-Rating-Analyzer/releases/download/v1.0.0/MovieRatingAnalyzer-Windows.zip)

1. Download the ZIP file.
2. Extract all files.
>cd ~/Movie-Rating-Analyzer

cat >> README.md <<'EOF'

## Quick Download (Windows)

No installation or compiler required.

[Download Movie Rating Analyzer v1.0](https://github.com/JoeShearer1/Movie-Rating-Analyzer/releases/download/v1.0.0/MovieRatingAnalyzer-Windows.zip)

1. Download the ZIP file.
2. Extract all files.
3. Double-click MovieAnalyzer.exe.

The required dataset is included.
