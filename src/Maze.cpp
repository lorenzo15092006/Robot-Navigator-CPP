#include "Maze.h"
#include <fstream>
#include <stdexcept>

Maze::Maze(const std::string& file_name) {
    std::ifstream file(file_name);          // Open the maze file for reading
    if(!file.is_open()) {
        throw std::runtime_error("Error: cannot open file " + file_name);
    }
    std::string line;
    while(std::getline(file, line)) {       // Read each line of the maze file
        if(line.empty()) {                  // Skip empty lines in the maze file
            continue;
        }
        if(static_cast<int>(line.size()) != dim) {      // Check if the number of columns in the line matches the expected dimension
            throw std::runtime_error("Error: invalid number of columns in maze file!");
        }
        matrix.push_back(line);             // Add the line to the maze matrix
    }
    if(static_cast<int>(matrix.size()) != dim) {        // Check if the number of rows in the maze matches the expected dimension
        throw std::runtime_error("Error: invalid number of rows in maze file!");
    }
	int start_count = 0;
    bool exit_found = false;                // Flag to check if the exit is found in the maze
    for(int i = 0; i < dim; i++) {
        for(int j = 0; j < dim; j++) {
			char v = matrix[i][j];          // Get the character at the current position in the maze
			if(v != 'E' && v != 'S' && v != '*' && v != ' ') {      // Check if the character is valid (E, S, *, or space)
				throw std::runtime_error(std::string("Error! Invalid char found in maze file: ") + v);
			}
            if(v == 'S') {
				start = Coordinates(i, j);  // If the start position is found, set the start position
				++start_count;              // Increment the count of start positions found
            }
			if(v == 'E') {                      
				exit_found = true;          // If the exit is found, set the flag to true
			}
        }
    }
    // Check if there is exactly one start position and at least one exit in the maze
	if(start_count > 1) {
        throw std::runtime_error("Error! Start positions found in maze file: " + std::to_string(start_count) + "!");
    }
    if(start_count == 0) {
        throw std::runtime_error("Error: start position not found in maze file!");
    }
	if(!exit_found) {
	    throw std::runtime_error("Error: exit not found in maze file!");
	}
}
int Maze::get_dim() const {
    return dim;
}
bool Maze::is_exit(Coordinates c) const {
    if(is_out_of_bound(c)) {                                
        return false;
    }
    return matrix[c.get_row()][c.get_column()] == 'E';      // Check if the character at the given coordinates is 'E' (exit)
}
bool Maze::is_wall(Coordinates c) const {
    if(is_out_of_bound(c)) {
        return true;                                        // Coordinates out of bounds are considered walls
    }
    return matrix[c.get_row()][c.get_column()] == '*';      // Check if the character at the given coordinates is '*' (wall)
}
bool Maze::is_out_of_bound(Coordinates c) const {
    return c.get_row() < 0 || c.get_row() >= dim || c.get_column() < 0 || c.get_column() >= dim;
}
Coordinates Maze::get_start() const {
    return start;
}