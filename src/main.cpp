#include "PROJECT_H.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {

    // Program should receive exactly 2 files:
    // one maze file and one path file
    if (argc != 3) {
        cout << "Error: Incorrect number of arguments\n";
        return 0;
    }

    // Read file names from command line arguments
    string mazeFile = argv[1];
    string pathFile = argv[2];

    D2_maze maze_given;

    // First load the maze file
    if (!maze_given.loadfile(mazeFile)) {
        cout << "error loading maze file\n";
        return 0;
    }

    // Maze should be square (N x N), not rectangular
    if (maze_given.getrows() != maze_given.getcols()) {
        cout << "invalid maze\n";
        return 0;
    }

    // Show the maze after successful loading
    cout << "Maze \n";
    maze_given.display();

    D1_path path_given;

    // Now load the path file
    if (!path_given.loadfile(pathFile)) {
        cout << "error loading path values\n";
        return 0;
    }

    // Display the loaded path
    cout << "path\n";
    path_given.display();

    // Check basic path rules:
    // values must be between 0 and 4,
    // and after 0 only 0s should come
    if (!path_given.validpath()) {
        cout << "invalid path values\n";
        return 0;
    }

    // Final step: simulate traversal on the maze
    // If all movement rules are satisfied, path is valid
    if (pathtravel::validate(maze_given, path_given)) {
        cout << "Path is valid";
    }
    else {
        cout << "path is invalid";
    }

    return 0;
}