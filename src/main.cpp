#include "Coordinates.h"
#include "Robot.h"
#include "RandomRobot.h"
#include "WavefrontRobot.h"
#include "Maze.h"
#include "Stats.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <iostream>
#include <stdexcept>
#include <chrono>

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));          // Seed the random number generator with the current time to ensure different random sequences on each run
    std::string file_name;
    std::cout<<"\n____________________ROBOT ESCAPE MAZE____________________________________________________________\n\n";
    std::cout<<"Please insert the maze file name: ";        
    std::getline(std::cin, file_name);                              // Prompt the user to input the maze file name and read it from standard input
    int escapes;                                                    // Variable to store the number of times the RandomRobot should try to escape the maze
    std::cout<<"Please insert how many times RandomRobot should try to escape the maze: ";
    std::cin>>escapes;                                              // Prompt the user to input how many times the RandomRobot should try to escape the maze and read it from standard input
    if(escapes <= 0 || std::cin.fail()) {                           // Check if the number of escapes is a positive integer
        std::cerr<<"Number of escapes must be a positive integer.\n"; 
        return 1;
    }
    try {
        std::cout<<"\n_________________________________________________________________________________________________\n\n";
        std::cout<<"MAZE: "<<file_name<<'\n';
        Maze m(file_name);                                          // Create the maze
        Coordinates st = m.get_start();                             // Set the start position
        std::cout<<"Start position: "<<st<<"\n\n";                  // Print the start position
        std::cout<<"__________WavefrontRobot is escaping the maze..._________________________________________________\n\n";
        WavefrontRobot bot_w(st);                                   // Create the WavefrontRobot
        auto w_start = std::chrono::steady_clock::now();
        int w_moves = bot_w.escape(m);                              // Call the escape function for the WavefrontRobot
        auto w_end = std::chrono::steady_clock::now();
        double w_time = std::chrono::duration<double, std::micro>(w_end - w_start).count(); // Calculate the time taken for the WavefrontRobot to escape the maze in microseconds
        std::cout <<"WavefrontRobot reached the exit in "<<w_time<<" microseconds after "<<w_moves<<" moves.\n";
        std::cout<<"\n__________RandomRobot is escaping the maze...____________________________________________________\n\n";
        std::vector<int> moves;                                     // Vector to store the number of moves for each escape attempt
        std::vector<double> times;                                  // Vector to store the time taken for each escape attempt
        for(int i = 0; i < escapes; ++i) {
            RandomRobot bot_r(st);                                  // Create the RandomRobot
            auto r_start = std::chrono::steady_clock::now();
            int r_moves = bot_r.escape(m);                          // Call the escape function for the RandomRobot
            auto r_end = std::chrono::steady_clock::now();
            double r_time = std::chrono::duration<double, std::micro>(r_end - r_start).count();   // Calculate the time taken for the RandomRobot to escape the maze in microseconds
            moves.push_back(r_moves);                               // Store the number of moves in the vector
            times.push_back(r_time);                                // Store the time in the vector
        }
        std::cout<<"RandomRobot reached the exit "<<escapes<<" times. These are its statistical data:\n\n";
        Stats::elaborate_stats(moves, times);                       // Call the function to elaborate the statistics of the RandomRobot's performance
    } catch(const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
    return 0;
}