#ifndef RANDOMROBOT_H_
#define RANDOMROBOT_H_
#include "Robot.h"

class RandomRobot : public Robot                // Derived class from Robot
{
    public:
        RandomRobot(Coordinates c);             // Constructor
        void move(const Maze& m) override;      // Override the move function
    private:
        Coordinates random_step();              // Generate a random step
};

#endif