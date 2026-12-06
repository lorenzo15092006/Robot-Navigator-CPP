#ifndef WAVEFRONTROBOT_H_
#define WAVEFRONTROBOT_H_
#include "Robot.h"
#include <vector>

class WavefrontRobot : public Robot
{
    public:
        WavefrontRobot(Coordinates c);                          // Constructor
        void move(const Maze&) override;                        // Override the move function
    private:
        std::vector<std::vector<int>> dist;                     // 2D vector to store the distances
        void matrix_bfs(const Maze& m);                         // Function to perform BFS and fill the distance matrix
        Coordinates get_newpos(const Coordinates& c) const;     // Get the new position based on the current position
};

#endif