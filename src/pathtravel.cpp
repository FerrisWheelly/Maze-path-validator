#include "PROJECT_H.h"
#include <iostream>
#include <vector>

using namespace std;

// This function checks whether the given path correctly solves the maze
bool pathtravel::validate(const D2_maze& maze_given, const D1_path& path_move) {
    vector<int> path = path_move.getpath();
    int rows = maze_given.getrows();
    int cols = maze_given.getcols();

    // Start traversal from the top-left corner
    int curX = 0, curY = 0;

    // Safety check: starting cell must be valid
    if (maze_given.getcell(0, 0) != 1) {
        cout << "Error: Start cell (0,0) is not 1." << endl;
        return false;
    }

    // Keep track of visited cells so that overlaps can be detected
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    visited[0][0] = true;

    // Go through each move one by one
    for (size_t i = 0; i < path.size(); i++) {
        int move = path[i];

        // If destination is already reached, only 0s should remain
        if (curX == rows - 1 && curY == cols - 1) {
            if (move != 0) {
                cout << "Error: Non-zero path entries found after reaching destination." << endl;
                return false;
            }
            else {
                continue;
            }
        }

        // 0 means path is stopping here
        if (move == 0) {
            if (curX == rows - 1 && curY == cols - 1) {
                return true;
            }
            else {
                cout << "Error: Path ended at (" << curX << "," << curY << ") instead of destination." << endl;
                return false;
            }
        }

        // Update current position according to move value
        if (move == 1) {
            curX--;   // move up
        }
        else if (move == 2) {
            curY++;   // move right
        }
        else if (move == 3) {
            curX++;   // move down
        }
        else if (move == 4) {
            curY--;   // move left
        }

        // Check if move takes us outside the maze
        if (curX < 0 || curX >= rows || curY < 0 || curY >= cols) {
            cout << "Error: Path went out of bounds." << endl;
            return false;
        }

        // Check if path enters a blocked cell
        if (maze_given.getcell(curX, curY) == 0) {
            cout << "Error: Path hit a wall at (" << curX << "," << curY << ")." << endl;
            return false;
        }

        // Check if path comes back to an already visited cell
        if (visited[curX][curY]) {
            cout << "Error: Path overlapped at (" << curX << "," << curY << ")." << endl;
            return false;
        }

        // Mark this cell as visited
        visited[curX][curY] = true;
    }

    // If loop ends without hitting 0, final position should still be destination
    if (curX == rows - 1 && curY == cols - 1) {
        return true;
    }
    else {
        cout << "Error: Path ended at (" << curX << "," << curY << ") instead of destination." << endl;
        return false;
    }
}