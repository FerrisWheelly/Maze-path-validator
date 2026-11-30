#ifndef PROJECT_H
#define PROJECT_H

#include <string>
#include <vector>
using namespace std;

// This class represents a single point (cell) in the maze
class D2_point {
private:
    int x, y;   // coordinates of the point

public:
    // Constructor with default values (0,0)
    D2_point(int x = 0, int y = 0);

    // Used to update the position
    void set(int x, int y);

    // Get x-coordinate
    int getx() const;

    // Get y-coordinate
    int gety() const;
};


// This class stores the maze and handles file loading/display
class D2_maze {
private:
    vector<vector<int>> maze;  // 2D structure to store maze values
    int rows, columns;        // dimensions of the maze

public:
    D2_maze();  // default constructor

    // Reads maze data from a file
    bool loadfile(const string& filename);

    // Prints the maze in grid format
    void display() const;

    // Getter for number of rows
    int getrows() const;

    // Getter for number of columns
    int getcols() const;

    // Returns value at position (x, y)
    int getcell(int x, int y) const;
};


// This class stores the path and handles validation of path format
class D1_path {
private:
    vector<int> path;   // stores movement steps

public:
    // Reads path values from file
    bool loadfile(const string& filename);

    // Displays path in readable form
    void display() const;

    // Returns the path vector
    vector<int> getpath() const;

    // Checks if path format is valid (0-4 rules)
    bool validpath() const;
};


// This class handles traversal logic (checking path against maze)
class pathtravel {
public:
    // Static function → no object needed to call it
    // Validates whether the given path solves the maze
    static bool validate(const D2_maze& maze, const D1_path& path);
};

#endif