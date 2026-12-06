#ifndef COORDINATES_H_
#define COORDINATES_H_
#include <ostream>

class Coordinates
{    public:   
        Coordinates();                                                  // Default constructor
        Coordinates(int row, int col);                                  // Parameterized constructor 
        Coordinates(const Coordinates&) = default;                      // Copy constructor
        Coordinates& operator=(const Coordinates&) = default;           // Assignment operator
        ~Coordinates() = default;                                       // Destructor
        int get_row() const;                                            // Getter for row
        int get_column() const;                                         // Getter for column
    private:
        int row;
        int column;
};

std::ostream& operator<<(std::ostream& os, const Coordinates& c);       // Overloaded output stream operator
bool operator==(const Coordinates& c1, const Coordinates& c2);          // Overloaded equality operator
bool operator!=(const Coordinates& c1, const Coordinates& c2);          // Overloaded inequality operator
Coordinates operator+(const Coordinates& c1, const Coordinates& c2);    // Overloaded addition operator

#endif