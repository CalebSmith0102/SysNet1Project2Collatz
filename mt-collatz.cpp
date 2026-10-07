#include <thread>
#include <iostream>
#include <vector>

//global data available to threads

int COUNTER = 0;

void Collatz(){

}

int main(int argc, char** argv){
    //make sure of 3 arguments
    if(argc != 3){
        std::cout << "Usage: ./mt-collatz <N> <T>" << std::endl;
        return 1;
    }
    //use argv[1] to assign N
    int N = std::stoi(argv[1]);
    //use argv[2] to assign T
    int T = std::stoi(argv[2]);

    //create vector of threads
    std::vector<std::thread> threads(T);

    //begine while loop w/ N as condition
    while(COUNTER < N){
        //for loop for thread creation
        for(int i = 0; i < T; i++){
            threads[i] = std::thread(Collatz);
        }
        //for loop for thread joining
        for(int i = 0; i < T; i++){
            threads[i].join();
        }
    }
}

