#include "Robot.h"
#include <stdexcept>

Robot::Robot(Coordinates c) {
    pos = c; 
}
Coordinates Robot::get_pos() const {
    return pos;
}
void Robot::set_pos(Coordinates c) {
    pos = c;
}
int Robot::escape(const Maze& m) {
    int moves = 0;
    while(!m.is_exit(get_pos())) {          // Keep moving until the robot reaches the exit
        if(moves >= max_moves) {            // If the maximum number of moves is exceeded
            throw std::runtime_error("Error: max moves exceeded, maze may be inescapable!");
        }
        move(m);                            // Move the robot
        ++moves;                            // Increment the number of moves
    }
    return moves;
}