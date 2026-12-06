#include "WavefrontRobot.h"
#include <stdexcept>
#include <queue>

WavefrontRobot::WavefrontRobot(Coordinates c) : Robot(c) {}
void WavefrontRobot::move(const Maze& m) {
    if(dist.empty()) {                          // If the distance matrix is empty, perform BFS to fill it
        matrix_bfs(m);
    }
    if(dist[(get_pos()).get_row()][(get_pos()).get_column()] == -1) {       // If the current position is unreachable by the wavefront algorithm (distance is -1), throw an exception
        throw std::logic_error("This maze is inescapable!"); 
    }
    else {
        set_pos(get_newpos(get_pos()));         // Set the new position based on the current position and the distance matrix
    }
}
void WavefrontRobot::matrix_bfs(const Maze& m) {
    int dim = m.get_dim();
    std::queue<Coordinates> queue;                                              // Queue to perform BFS
    dist = std::vector<std::vector<int>>(dim, std::vector<int>(dim, -1));       // Initialize the distance matrix with -1 (unvisited)
    // Find the exit position(s) in the maze and set their distance to 0, then add them to the queue
    for(int i = 0; i < dim; ++i) {
        for(int j = 0; j < dim; ++j) {
            if(m.is_exit(Coordinates(i, j))) {
                dist[i][j] = 0;
                queue.push(Coordinates(i, j));
            }
        }
    }
    // Perform BFS to fill the distance matrix with the minimum distance from each cell to the nearest exit
    while(!queue.empty()) {     // Continue the process until all reachable cells have been processed
        Coordinates f = queue.front();
        queue.pop();
        // Check the 8 neighboring cells (up, down, left, right, and diagonals) of the current cell
        for(int i = -1; i < 2; ++i) {
            for(int j = -1; j < 2; ++j) {
                if(i == 0 && j == 0) { continue; }                                  // Skip the current cell
                int cell_r = f.get_row() + i;
                int cell_c = f.get_column() + j;
                Coordinates cell = Coordinates(cell_r, cell_c);                     // Create a Coordinates object for the neighboring cell
                // If the neighboring cell is not a wall and has not been visited yet (distance is -1), set its distance and add it to the queue
                if(!m.is_wall(cell) && dist[cell_r][cell_c] == -1) {
                    dist[cell_r][cell_c] = dist[f.get_row()][f.get_column()] + 1;
                    queue.push(cell);
                }
            }
        }
    }
}
Coordinates WavefrontRobot::get_newpos(const Coordinates& c) const {    
    Coordinates newpos = c;
    int min = dist[c.get_row()][c.get_column()];                        // Initialize the minimum distance with the distance of the current position
    int row_dim = dist.size();                                          // Get the number of rows in the distance matrix
    int col_dim = dist[0].size();                                       // Get the number of columns in the distance matrix
    // Iterate through the 8 neighboring cells (up, down, left, right, and diagonals) to find the cell with the minimum distance
    for(int i = -1; i < 2; ++i) {
        for(int j = -1; j < 2; ++j) {                   
            if(i == 0 && j == 0) { continue; }                          // Skip the current position
            int ro = c.get_row() + i;
            int co = c.get_column() + j;
            // Check if the neighboring cell is within bounds and has a valid distance (not -1), and if its distance is less than the current minimum distance
            if(ro >= 0 && ro < row_dim && co >= 0 && co < col_dim) {
                if(dist[ro][co] != -1 && dist[ro][co] < min) {
                    min = dist[ro][co];                                 // Update the minimum distance
                    newpos = Coordinates(ro, co);                       // Update the new position to the chosen neighboring cell
                }
            }
        }
    }
    return newpos;    
}