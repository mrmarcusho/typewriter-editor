/*
 *  Editor.cpp
 *  Marcus Ho
 *  Feb 2026
 *
 *  CS 15 Proj 2: Typewriter
 *
 *  Implementation of the Editor class, a terminal-based
 *  text editor that supports typing, cursor movement,
 *  undo/redo, and saving.
 */

#include "Editor.h"
#include <fstream>
#include <string>

using namespace std; 

/*
 * name: Editor()
 * purpose: Constructor that initializes the editor by reading lines
 *          from a file and setting up cursor position
 * arguments: std::string filename - the file to open for editing
 * returns: none
 * effects: Populates lines vector from file, sets cursor to (0,0),
 *          stores filename
 */
Editor::Editor(string filename) {
    std::ifstream infile; 
    infile.open(filename); 

    if (infile.is_open()) {
        string line; 
        while (getline(infile, line)) {
            lines.push_back(line); 
        }
    } else {
        lines.push_back("");
    }

    cursorCol = 0; 
    cursorLine = 0; 
    vfilename = filename; 
}

/*
 * name: Editor()
 * purpose: Constructor that initializes the editor by reading lines
 *          from a file and setting up cursor position, with logging
 * arguments: std::string filename - the file to open for editing
 *            std::string logfile - the log file for recording keystrokes
 * returns: none
 * effects: Populates lines vector from file, sets cursor to (0,0),
 *          stores filename, starts log mode on the UI
 */
Editor::Editor(string filename, string logfile) {
    std::ifstream infile; 
    infile.open(filename); 

    if (infile.is_open()) {
        string line; 
        while (getline(infile, line)) {
            lines.push_back(line); 
        }
    } else {
        lines.push_back("");
    }

    cursorCol = 0; 
    cursorLine = 0; 
    vfilename = filename; 
    ui.startLogMode(logfile); 
}

/*
 * name: ~Editor()
 * purpose: Destructor for the Editor class
 * arguments: none
 * returns: none
 * effects: none
 */
Editor::~Editor() {}

/*
 * name: handleCommand()
 * purpose: Processes a commandmode keystroke 
 * arguments: none
 * returns: bool - true if the editor should exit, false otherwise
 * effects: May save the file, close the UI, or modify undo/redo stacks
 */
bool Editor::handleCommand() {
    int cmdModeInput = ui.getChar();
    if (cmdModeInput == 's') {
        save();
    } else if (cmdModeInput == 'x') {
        quit();
        return true;
    } else if (cmdModeInput == 'u') {
        undo();
    } else if (cmdModeInput == 'r') {
        redo();
    }
    return false;
}

/*
 * name: handleBackspace()
 * purpose: Pushes onto the undo stack and
 *          performs the backspace operation
 * arguments: none
 * returns: none
 * effects: Pushes to undoStack, clears redoStack, modifies lines
 *          and cursor position via backspace()
 */
void Editor::handleBackspace() {
    //don't push if at beginning of doc 
    if (cursorCol == 0 and cursorLine == 0) {
        //do nothing
    } else if (cursorCol != 0) {
        //deleting a regular character
        char deleted = lines[cursorLine][cursorCol - 1];
        undoStack.push(deleted, true, cursorLine, cursorCol - 1);
        redoStack.clear();
    } else {
        //deleting a newline (merging lines)
        undoStack.push('\n', true, cursorLine - 1,
                       lines[cursorLine - 1].length());
        redoStack.clear();
    }
    backspace();
}

/*
 * name: run()
 * purpose: Main loop that renders the editor and processes user input
 *          including typing, backspace, arrow keys, and command mode
 *          (save, quit, undo, redo)
 * arguments: none
 * returns: none
 * effects: Modifies lines, cursorCol, cursorLine, undoStack, redoStack;
 *          renders UI continuously until the user quits
 */
void Editor::run() {
    ui.render(lines, cursorCol, cursorLine);
    while (true) {
        int input = ui.getChar();
        // ESC key enters command mode
        if (input == 27) {
            if (handleCommand()) { return; }
        // printable ASCII characters
        } else if (input >= 32 and input <= 126) {
            lines[cursorLine].insert(cursorCol, 1, input);
            undoStack.push(input, false, cursorLine, cursorCol);
            redoStack.clear();
            cursorCol++;
        // Enter key
        } else if (input == 10) {
            undoStack.push('\n', false, cursorLine, cursorCol);
            redoStack.clear();
            newLine();
        } else if (input == KEY_BACKSPACE) {
            handleBackspace();
        } else if (input == KEY_LEFT) {
            leftArrow();
        } else if (input == KEY_RIGHT) {
            rightArrow();
        } else if (input == KEY_UP) {
            upArrow();
        } else if (input == KEY_DOWN) {
            downArrow();
        }

        ui.render(lines, cursorCol, cursorLine);
    }
}

/*
 * name: save()
 * purpose: Writes the current contents of the editor to the file
 * arguments: none
 * returns: none
 * effects: Overwrites the file at vfilename with the contents of lines,
 *          displays a save message on the UI
 */
void Editor::save() {
    ofstream file;
    file.open(vfilename); 
    
    for (size_t i = 0; i < lines.size(); i++) {
        file << lines[i] << endl;
    }
    ui.displaySaveMessage();
}

/*
 * name: quit()
 * purpose: Prompts the user to save, then closes the UI
 * arguments: none
 * returns: none
 * effects: May save the file if the user chooses to, closes the UI
 */
void Editor::quit() {
    bool choice = ui.savePrompt();
    if (choice) {
        save();
    }
    ui.close();
}

/*
 * name: newLine()
 * purpose: Inserts a new line at the cursor position, splitting the
 *          current line into two
 * arguments: none
 * returns: none
 * effects: Splits the current line at cursorCol, inserts the remainder
 *          as a new line below, advances cursorLine and resets cursorCol
 */
void Editor::newLine() {
    //store the substring after the cursor
    string newLine = lines[cursorLine].substr(cursorCol);
    //create a new line that is the substring
    lines.insert(lines.begin() + cursorLine + 1, newLine);
    //set the current line to be the beginning to where we made a new line 
    lines[cursorLine] = lines[cursorLine].substr(0, cursorCol);
    cursorLine++; 
    cursorCol = 0;
}

/*
 * name: backspace()
 * purpose: Deletes the character before the cursor, or merges the
 *          current line with the previous line if at column 0
 * arguments: none
 * returns: none
 * effects: Modifies lines vector and updates cursorCol and cursorLine
 */
void Editor::backspace() {
    //case 1: cursor is at the begining of the doc
    if (cursorCol == 0 and cursorLine == 0) {
        return;
    }

    //case 2: cursor is in the middle of line, we delete character right before
    //the cursor
    if (cursorCol != 0) {
        lines[cursorLine].erase(cursorCol - 1, 1); 
        cursorCol--;
        return; 
    }

    //case 3: the cursor is at the beginning of the line, we have to 
    //attach the line to the end of the line before it 
    int prevLength = lines[cursorLine - 1].length();
    string attachedLine = lines[cursorLine].substr(cursorCol); 
    lines[cursorLine - 1] = lines[cursorLine - 1] + attachedLine;
    lines.erase(lines.begin() + cursorLine); 
    cursorLine--;
    cursorCol = prevLength; 
}

/*
 * name: leftArrow()
 * purpose: Moves the cursor one position to the left, wrapping to the
 *          end of the previous line if at column 0
 * arguments: none
 * returns: none
 * effects: Modifies cursorCol and possibly cursorLine
 */
void Editor::leftArrow() {
    //case 1: cursorCol > 0 we just go left
    if (cursorCol > 0) {
        cursorCol--; 
        return; 
    }

    //case 2: cursor is at 0 and we are not at the first line 
    if (cursorCol == 0 and cursorLine > 0) {
        cursorLine--; 
        cursorCol = lines[cursorLine].length(); 
        return; 
    }

    //case 3: we are the first character
    if (cursorCol == 0 and cursorLine == 0) {
        return;
    }
}

/*
 * name: rightArrow()
 * purpose: Moves the cursor one position to the right, wrapping to the
 *          beginning of the next line if at the end of the current line
 * arguments: none
 * returns: none
 * effects: Modifies cursorCol and possibly cursorLine
 */
void Editor::rightArrow() {
    //case 1: if cursorCol < end of the line, we just go right
    int lineLength = lines[cursorLine].length();  
    if (cursorCol < lineLength) {
        cursorCol++; 
        return; 
    }

    //case 2: if we are the end of the line and we are not at the last line 
    if (cursorCol == lineLength and cursorLine < lines.size() - 1) {
        cursorLine++; 
        cursorCol = 0; 
        return; 
    }

    //case 3: we are the last character on the last line 
    if (cursorCol == lineLength and cursorLine == lines.size() - 1) {
        return; 
    }
}

/*
 * name: upArrow()
 * purpose: Moves the cursor up one visual line, handling line wrapping
 *          across the terminal width
 * arguments: none
 * returns: none
 * effects: Modifies cursorCol and possibly cursorLine
 */
void Editor::upArrow() {
    int termWidth = ui.getTerminalWidth();

    //case 1: current line wraps before cursor, move up one visual line
    if (cursorCol >= termWidth) {
        cursorCol -= termWidth;
        return;
    } else if (cursorLine == 0) {
        return;
    }

    int prevLineLength = lines[cursorLine - 1].length();
    //the col where the last visual line starts
    int lastWrapStart = (prevLineLength / termWidth) * termWidth;
    int target = lastWrapStart + cursorCol;
    cursorLine--;

    //case 2: if the previous visual line is shorter than the current
    if (target > prevLineLength) {
        cursorCol = prevLineLength;
    //case 3: land on last visual line of previous line
    } else {
        cursorCol = target;
    }
}

/*
 * name: downArrow()
 * purpose: Moves the cursor down one visual line, handling line wrapping
 *          across the terminal width
 * arguments: none
 * returns: none
 * effects: Modifies cursorCol and possibly cursorLine
 */
void Editor::downArrow() {
    //case 1: the current line wraps after the cursor
    int termWidth = ui.getTerminalWidth(); 
    //condition is we check if there is a visual line underneath the line
    int lineLen = (int)lines[cursorLine].length();
    if (cursorCol + termWidth <= lineLen) {
        cursorCol += termWidth;
        return;
    }
    //next visual row exists but is shorter than cursor offset
    int nextRowStart = ((cursorCol / termWidth) + 1) * termWidth;
    if (nextRowStart < lineLen) {
        cursorCol = lineLen;
        return;
    }

    //case 2: we are on the last line in Vector
    if (cursorLine == (int)lines.size() - 1) {
        return;
    }

    //case 3: move to next line, keeping the same visual column offset
    cursorLine++;
    int offset = cursorCol % termWidth;
    int nextLineLength = lines[cursorLine].length();
    if (offset > nextLineLength) {
        cursorCol = nextLineLength;
    } else {
        cursorCol = offset;
    }
}

/*
 * name: undoAction()
 * purpose: Reverses a single action on the lines vector
 * arguments: ActionStack::Action a - the action to reverse
 * returns: none
 * effects: Modifies lines by erasing an inserted char or re-inserting
 *          a deleted char (including newline splits/merges)
 */
void Editor::undoAction(ActionStack::Action a) {
    // was an insertion: undo by erasing
    if (not a.deleted) {
        if (a.character == '\n') {
            // merge the line below back into this one
            string attachedLine = lines[a.line + 1];
            lines[a.line] = lines[a.line] + attachedLine;
            lines.erase(lines.begin() + a.line + 1);
        } else {
            lines[a.line].erase(a.column, 1);
        }
    // was a deletion: undo by re-inserting
    } else {
        if (a.character == '\n') {
            // re-split the line to restore the deleted newline
            string remainder = lines[a.line].substr(a.column);
            lines[a.line] = lines[a.line].substr(0, a.column);
            lines.insert(lines.begin() + a.line + 1, remainder);
        } else {
            lines[a.line].insert(a.column, 1, a.character);
        }
    }
}

/*
 * name: undo()
 * purpose: Undoes the most recent group of actions (batching consecutive
 *          same-type non-newline actions together)
 * arguments: none
 * returns: none
 * effects: Reverses actions from undoStack, pushes them onto redoStack,
 *          modifies lines, cursorCol, and cursorLine
 */
void Editor::undo() {
    if (undoStack.isEmpty()) { return; }

    bool del = undoStack.top().deleted;
    bool isNewLine = (undoStack.top().character == '\n');

    // undo the first action always
    ActionStack::Action a = undoStack.top();
    undoAction(a);
    cursorCol = a.column;
    cursorLine = a.line;
    redoStack.push(a);
    undoStack.pop();

    // keep undoing consecutive Action types
    while (not isNewLine and not undoStack.isEmpty()
           and undoStack.top().deleted == del
           and undoStack.top().character != '\n') {
        a = undoStack.top();
        undoAction(a);
        cursorCol = a.column;
        cursorLine = a.line;
        redoStack.push(a);
        undoStack.pop();
    }
    // for deletions, adjust cursor back to where user started deleting
    if (del) {
        if (isNewLine) {
            cursorLine++;
            cursorCol = 0;
        } else {
            cursorCol++;
        }
    }
}

/*
 * name: redoAction()
 * purpose: Re-applies a single action on the lines vector
 * arguments: ActionStack::Action a - the action to re-apply
 * returns: none
 * effects: Modifies lines by re-inserting an inserted char or re-erasing
 *          a deleted char (including newline splits/merges)
 */
void Editor::redoAction(ActionStack::Action a) {
    // was an insertion: redo by re-inserting
    if (not a.deleted) {
        if (a.character == '\n') {
            // re-split the line to restore the newline
            string remainder = lines[a.line].substr(a.column);
            lines[a.line] = lines[a.line].substr(0, a.column);
            lines.insert(lines.begin() + a.line + 1, remainder);
        } else {
            lines[a.line].insert(a.column, 1, a.character);
        }
    // was a deletion: redo by re-erasing
    } else {
        if (a.character == '\n') {
            // merge the line below back into this one
            string attachedLine = lines[a.line + 1];
            lines[a.line] = lines[a.line] + attachedLine;
            lines.erase(lines.begin() + a.line + 1);
        } else {
            lines[a.line].erase(a.column, 1);
        }
    }
}

/*
 * name: redo()
 * purpose: Redoes the most recent group of undone actions (batching
 *          consecutive same-type non-newline actions together)
 * arguments: none
 * returns: none
 * effects: Re-applies actions from redoStack, pushes them onto undoStack,
 *          modifies lines, cursorCol, and cursorLine
 */
void Editor::redo() {
    if (redoStack.isEmpty()) { return; }

    bool del = redoStack.top().deleted;
    bool isNewLine = (redoStack.top().character == '\n');

    // redo the first action always
    ActionStack::Action a = redoStack.top();
    redoAction(a);
    cursorCol = a.column;
    cursorLine = a.line;
    undoStack.push(a);
    redoStack.pop();

    // keep redoing consecutive same-type actions 
    while (not isNewLine and not redoStack.isEmpty()
           and redoStack.top().deleted == del
           and redoStack.top().character != '\n') {
        a = redoStack.top();
        redoAction(a);
        cursorCol = a.column;
        cursorLine = a.line;
        undoStack.push(a);
        redoStack.pop();
    }
    // for insertions, advance cursor past re-inserted content
    if (not del) {
        if (isNewLine) {
            cursorLine++;
            cursorCol = 0;
        } else {
            cursorCol++;
        }
    }
}