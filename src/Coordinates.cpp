#include "Coordinates.h"
#include <ostream>

Coordinates::Coordinates() {
    this->row = 0;
    this->column = 0;
}
Coordinates::Coordinates(int row, int col) {
    this->row = row;
    this->column = col;
}

int Coordinates::get_row() const { return this->row; }
int Coordinates::get_column() const { return this->column; }

std::ostream& operator<<(std::ostream& os, const Coordinates& c) {                      // It prints the coordinates in the format (row, column)
    os << "(" << c.get_row() << ", " << c.get_column() << ")";
    return os;
}
bool operator==(const Coordinates& c1, const Coordinates& c2) {
    return c1.get_row() == c2.get_row() && c1.get_column() == c2.get_column();          // It compares two Coordinates objects for equality based on their row and column values
}
bool operator!=(const Coordinates& c1, const Coordinates& c2) { return !(c1 == c2); }   // It compares two Coordinates objects for inequality
Coordinates operator+(const Coordinates& c1, const Coordinates& c2) {
    return Coordinates(c1.get_row() + c2.get_row(), c1.get_column() + c2.get_column());
}