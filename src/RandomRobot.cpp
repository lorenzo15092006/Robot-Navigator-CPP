#include "RandomRobot.h"
#include <cstdlib>
#include <stdexcept>

RandomRobot::RandomRobot(Coordinates c) : Robot(c) {}
void RandomRobot::move(const Maze& m) {
    bool trapped = true;                            // Flag to check if the robot is trapped (surrounded by walls)
    // Check the 8 neighboring cells (up, down, left, right, and diagonals) to see if there is at least one valid move
    for(int i = -1; i <= 1 && trapped; ++i) {
        for(int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue;
            if (!m.is_wall(get_pos() + Coordinates(i, j))) {
                trapped = false;                    // If there is at least one valid move, set the trapped flag to false
                break;
            }
        }
    }
    if(trapped) {                                   // If the robot is trapped (surrounded by walls), throw an exception
        throw std::logic_error("RandomRobot is trapped!");
    }
    Coordinates new_pos;
    do{
        new_pos = get_pos() + random_step();        // Generate a new position by adding a random step to the current position
    } while (m.is_wall(new_pos));                   // Keep generating new positions until a valid one is found
    set_pos(new_pos);                               // Set the new position
}
Coordinates RandomRobot::random_step() {            // Generate a random step in one of the 8 possible directions (up, down, left, right, and diagonals)     
    int dir = std::rand() % 8;                      // Generate a random number between 0 and 7
    switch (dir) {
    case 0: return Coordinates(-1, -1);             // Up-left
    case 1: return Coordinates(-1, 0);              // Up
    case 2: return Coordinates(-1, 1);              // Up-right
    case 3: return Coordinates(0, -1);              // Left
    case 4: return Coordinates(0, 1);               // Right
    case 5: return Coordinates(1, -1);              // Down-left
    case 6: return Coordinates(1, 0);               // Down
    default: return Coordinates(1, 1);              // Down-right
    }
}