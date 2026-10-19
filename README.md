# Project 2: Collatz

## Authors
Caleb Smith and Benjamin Tran

## Compilation
Compile using:

    g++ -std=c++11 -g -Wall -pthread mt-collatz.cpp -o mt-collatz

Or use the Makefile:

    make

## Running the Program
Usage:

    ./mt-collatz <N> <T> [-nolock]

Arguments:
- N: the largest starting number, must be positive interger
- T: the number of worker threads, must be positive interger
- -nolock: disables mutex locks, optional

Example with locks:

    ./mt-collatz 1000000 4

Example without locks:

    ./mt-collatz 1000000 4 -nolock

## Output

To save outputs:

    ./mt-collatz 1000000 4 > histogram.csv 2> timing.csv

## Cleaning
Remove the compiled program using:

    make clean

## Problems Encountered
[Describe any significant problems and how they were resolved.
If there were none, replace this text with:
"No significant problems were encountered."]

## Files
- mt-collatz.cpp: source code
- Makefile: Build and clean instructions
- README.md: usage instructions and manual
- report.pdf: results, analysis, and conclusions
- Excel.xlsx: charts to compare