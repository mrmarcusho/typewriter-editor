/*
 *  main.cpp
 *  Marcus Ho
 *  Feb 2026
 *
 *  CS 15 Proj 2: Typewriter
 *
 *  Driver for the Typewriter program. 
 *  An optional log file can be provided to record keystrokes.
 *  Main.cpp serves as the overall conductor of the program. 
 */

#include "Editor.h"
#include <iostream>

using namespace std;

/*
 * name: main()
 * purpose: Entry point that parses command-line arguments and starts
 *          the editor
 * arguments: int argc - number of command-line arguments
 *            char *argv[] - array of command-line arguments
 * returns: int - 0 on success, 1 on incorrect usage
 * effects: Creates an Editor instance and runs the main editing loop
 */
int main(int argc, char *argv[]) {
    if (argc != 2 && argc != 3) {
        cerr << "Usage: ./typewriter textFile [logFile]" << endl; 
        return 1; 
    }

    if (argc == 2) {
        string filename = argv[1]; 
        Editor editor(filename);
        editor.run();  
    }

    if (argc == 3) {
        string filename = argv[1]; 
        string logFile = argv[2]; 
        Editor editor(filename, logFile);
        editor.run(); 
    }
}