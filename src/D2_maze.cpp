#include "PROJECT_H.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

// Default constructor → initialize empty maze
D2_maze::D2_maze() {
    rows = 0;
    columns = 0;
}

// This function reads the maze file and stores it in a 2D vector
bool D2_maze::loadfile(const string& filename) {
    ifstream fin(filename);   // try opening file

    // If file cannot be opened, return error
    if (!fin) {
        cout << "Error: Unable to open maze file: " << filename << endl;
        return false;
    }

    // Clear previous data before loading new maze
    maze.clear();
    rows = 0;
    columns = 0;

    string line;
    int expectedCols = -1;   // used to ensure all rows have same size
    int lineNumber = 0;      // for debugging and error messages

    // Read file line by line
    while (getline(fin, line)) {
        lineNumber++;

        // Skip empty lines
        if (line.empty()) {
            continue;
        }

        vector<int> row;
        stringstream ss(line);
        string value;

        // Split each line by commas
        while (getline(ss, value, ',')) {

            // Skip empty tokens (extra commas or spaces)
            if (value.empty()) {
                continue;
            }

            int cell;

            // Try converting string to integer
            try {
                cell = stoi(value);
            }
            catch (...) {
                cout << "Error: Non-numeric value found in maze file at line "
                     << lineNumber << endl;
                return false;
            }

            // Only 0 and 1 are allowed in maze
            if (cell != 0 && cell != 1) {
                cout << "Error: Invalid maze value " << cell
                     << " found at line " << lineNumber
                     << ". Maze can contain only 0 or 1." << endl;
                return false;
            }

            // Add valid cell to row
            row.push_back(cell);
        }

        // Skip if row is empty after processing
        if (row.empty()) {
            continue;
        }

        // First row → set expected column count
        if (expectedCols == -1) {
            expectedCols = row.size();
        }
        // For next rows → check consistency
        else if ((int)row.size() != expectedCols) {
            cout << "Error: Maze rows have unequal number of columns at line "
                 << lineNumber << endl;
            return false;
        }

        // Add row to maze
        maze.push_back(row);
    }

    fin.close();   // done reading file

    // Set final dimensions
    rows = maze.size();
    columns = (rows > 0) ? maze[0].size() : 0;

    // Check if maze is empty or invalid
    if (rows == 0 || columns == 0) {
        cout << "Error: Maze file is empty or invalid." << endl;
        return false;
    }

    // Starting cell must always be 1 (as per problem statement)
    if (maze[0][0] != 1) {
        cout << "Error: Starting cell (0,0) must be 1." << endl;
        return false;
    }

    return true;   // maze loaded successfully
}

// Display maze in grid format
void D2_maze::display() const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            cout << maze[i][j] << " ";
        }
        cout << endl;
    }
}

// Getter for number of rows
int D2_maze::getrows() const {
    return rows;
}

// Getter for number of columns
int D2_maze::getcols() const {
    return columns;
}

// Returns value at given position (x, y)
int D2_maze::getcell(int x, int y) const {

    // If indices are out of bounds, return -1 (invalid access)
    if (x < 0 || x >= rows || y < 0 || y >= columns) {
        return -1;
    }

    return maze[x][y];
}