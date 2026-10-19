# Project 2: Collatz

## Authors
Caleb Smith and Benjamin Tran

## Problems
A weird issue of the work loop had to move it to Collatz instead of Main. It would just create and join threads.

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
## Running the Experiments

Use N = 1,000,000 
1–8 threads, running each thread count 10 times.

### With Locks

```bash
for t in {1..8}; do for run in {1..10}; do ./mt-collatz 1000000 "$t" > /dev/null; done; done 2> timing-lock.csv
```

### Without Locks 
```bash
for t in {1..8}; do for run in {1..10}; do ./mt-collatz 1000000 "$t" -nolock > /dev/null; done; done 2> timing-nolock.csv
```
## Output

To save outputs:

    ./mt-collatz 1000000 4 > histogram.csv 2> timing.csv

## Cleaning
Remove the compiled program using:

    make clean


## Files
- mt-collatz.cpp: source code
- Makefile: Build and clean instructions
- README.md: usage instructions and manual
- report.pdf: results, analysis, and conclusions
- Excel.xlsx: charts to compare