#include "PROJECT_H.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

// This function reads the path file and stores values into the vector
bool D1_path::loadfile(const string& filename) {
    ifstream fin(filename);   // try opening the file

    // If file can't be opened, print error and stop
    if (!fin) {
        cout << "Error: Unable to open path file: " << filename << endl;
        return false;
    }

    path.clear();   // clear any old data before loading new one
    string line;
    int lineNumber = 0;      // helps in debugging errors
    bool zeroFound = false;  // used to check proper termination
    int nonEmptyLines = 0;   // to ensure only one path is present

    // Read file line by line
    while (getline(fin, line)) {

        // Ignore blank lines or lines with only spaces/tabs
        if (line.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }

        lineNumber++;
        nonEmptyLines++;

        // If more than one non-empty line is found → invalid (multiple paths)
        if (nonEmptyLines > 1) {
            cout << "Error: Multiple paths in path file" << endl;
            return false;
        }

        // Replace commas with spaces to simplify parsing
        for (char &ch : line) {
            if (ch == ',') {
                ch = ' ';
            }
        }

        stringstream ss(line);
        int move;

        // Extract each integer value from the line
        while (ss >> move) {

            // Path values must be between 0 and 4 only
            if (move < 0 || move > 4) {
                cout << "Error: Invalid path value " << move
                     << " found at line " << lineNumber
                     << ". Path can contain only 0,1,2,3,4." << endl;
                return false;
            }

            // Once 0 appears, only 0s should follow (end of path)
            if (zeroFound && move != 0) {
                cout << "Error: Invalid path format at line " << lineNumber
                     << ". Once 0 appears, all following values must also be 0." << endl;
                return false;
            }

            // Mark that termination has started
            if (move == 0) {
                zeroFound = true;
            }

            // Store the valid move
            path.push_back(move);
        }
    }

    fin.close();   // close file after reading

    // If nothing was read, file is empty or invalid
    if (path.empty()) {
        cout << "Error: Path file is empty." << endl;
        return false;
    }

    return true;   // everything loaded successfully
}

// Function to display path values in a readable format
void D1_path::display() const {
    for (int i = 0; i < path.size(); i++) {
        cout << path[i] << " ";
    }
    cout << endl;
}

// Getter function to return the path vector
vector<int> D1_path::getpath() const {
    return path;
}

// This function checks if the stored path is logically valid
bool D1_path::validpath() const {

    // Path should not be empty
    if (path.empty()) {
        return false;
    }

    bool zeroFound = false;

    // Traverse through each move in the path
    for (int move : path) {

        // Safety check: value should be between 0 and 4
        if (move < 0 || move > 4) {
            return false;
        }

        // After encountering 0, only 0s are allowed
        if (zeroFound) {
            if (move != 0) {
                return false;
            }
        } else {
            if (move == 0) {
                zeroFound = true;
            }
        }
    }

    return true;   // path satisfies all rules
}