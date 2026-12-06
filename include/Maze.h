#ifndef MAZE_H_
#define MAZE_H_
#include "Coordinates.h"
#include <vector>
#include <string>

class Maze
{
    public:
        Maze(const std::string& file_name);             // Constructor that reads the maze from a file
        Maze(const Maze&) = delete;                     // Copy constructor
        Maze(Maze&&) = delete;                          // Move constructor
        Maze& operator=(const Maze&) = delete;          // Assignment operator
        Maze& operator=(Maze&&) = delete;               // Move assignment operator
        ~Maze() = default;                              // Destructor
        int get_dim() const;                            // Getter for dimension
        bool is_exit(Coordinates c) const;              // Check if the given coordinates are at the exit
        bool is_wall(Coordinates c) const;              // Check if the given coordinates are at a wall
        bool is_out_of_bound(Coordinates c) const;      // Check if the given coordinates are out of bounds
        Coordinates get_start() const;                  // Getter for start position
    private:
        std::vector<std::string> matrix;                // 2D vector to store the maze    
        static constexpr int dim = 9;                   // FIXED DIMENSION OF THE MAZE
        Coordinates start;                              
};

#endif