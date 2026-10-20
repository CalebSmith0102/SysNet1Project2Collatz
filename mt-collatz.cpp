/**
 * This program calculates the Collatz runtimes for numbers from 1 to N using T threads.
 * 
 * @author Caleb Smith
 * @author Benjamin Tran
 * @date 10/20/2026
 * @info Course COP4634
 */

#include <thread>
#include <iostream>
#include <vector>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <string>

//global data available to threads
int COUNTER = 0;
int N;
long long histogram[1001] = {};
bool useLocks = true;
std::mutex counterLock;
std::mutex histogramLock;

/**
 * Thread function that calculates the Collatz sequence for numbers from 1 to N
 */
void Collatz(){
    // Implementation for Collatz sequence calculation
    while(true){
        if(useLocks){
            counterLock.lock(); // Lock before checking the counter
        }

        if(COUNTER >= N){       // Stop when all numbers are assigned
            if(useLocks){
                counterLock.unlock();
            }
            return;
        }
        
        COUNTER++;                   // Select the next number
        long long current = COUNTER; // Save it for this thread

        if(useLocks){
            counterLock.unlock();
        }

        long long steps = 0; // Count the Collatz steps
        long long value = current; // Start with the selected number

        while(value != 1){
            if(value % 2 == 0){
                value /= 2;
            } else {
                value = 3 * value + 1;
            }
            steps++;
        }

        if(useLocks){
            histogramLock.lock();    // Protect the histogram update
        }

        // Update the histogram with the number of steps
        {
            if(steps <= 1000){
                histogram[steps]++;
            }
        }

        if(useLocks){
            histogramLock.unlock();  // Release the histogram lock
        }
    }

}

int main(int argc, char** argv){
    //make sure of 3 arguments or 4 with -nolock
    if(argc != 3 && argc != 4){
        std::cout << "Usage: ./mt-collatz <N> <T> [-nolock]"
                  << std::endl;
        return 1;
    }

    int T; // Number of threads

    try{
        // Use argv[1] to assign N
        N = std::stoi(argv[1]);

        // Use argv[2] to assign T
        T = std::stoi(argv[2]);
    } catch(...){
        std::cerr << "N and T must be integers.\n";
        return 1;
    }

    // Both inputs must be positive
    if(N <= 0 || T <= 0){
        std::cerr << "N and T must be positive.\n";
        return 1;
    }

    // Check the optional -nolock argument
    if(argc == 4){
        if(std::string(argv[3]) != "-nolock"){
            std::cerr << "Optional argument must be -nolock.\n";
            return 1;
        }
        useLocks = false;
    }

    // vector of threads creation
    std::vector<std::thread> threads(T);

    // start measuring elapsed time
    auto start = std::chrono::steady_clock::now();

    // For loop for thread creation
    for(int i = 0; i < T; i++){
        threads[i] = std::thread(Collatz);
    }

    // For loop for thread joining
    for(int i = 0; i < T; i++){
        threads[i].join();
    }

    // Stop everything and measure elapsed time
    auto finish = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = finish - start;

    // Print timing
    std::cerr << N << "," << T << ","
              << std::fixed << std::setprecision(9)
              << elapsed.count() << "\n";

    // Print histogram
    for(int i = 0; i <= 1000; i++){
        std::cout << i << "," << histogram[i] << "\n";
    }

    return 0;
}