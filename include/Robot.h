#ifndef ROBOT_H
#define ROBOT_H
#include "Coordinates.h"
#include "Maze.h"

class Robot
{
    public:
        Robot(const Robot&) = delete;                   // Copy constructor
        Robot(Robot&&) = delete;                        // Move constructor
        Robot& operator=(const Robot&) = delete;        // Assignment operator
        Robot& operator=(Robot&&) = delete;             // Move assignment operator
        virtual ~Robot() = default;                     // Destructor
        Coordinates get_pos() const;                    // Getter for current position
        virtual void move(const Maze& m) = 0;           // Pure virtual function for moving
        int escape(const Maze& m);                      // Function to escape the maze, iterates move until the robot reaches the exit or exceeds max_moves
    protected:
        Robot(Coordinates c);                           // Constructor
        void set_pos(Coordinates c);                    // Setter for current position
    private:
        Coordinates pos;
        static constexpr int max_moves = 100000000;     // MAXIMUM NUMBER OF MOVES (robot lost or maze inescapable) 
};

#endif 