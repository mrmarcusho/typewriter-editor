/*
 *  Editor.h
 *  Marcus Ho
 *  Feb 2026
 *
 *  CS 15 Proj 2: Typewriter
 *
 *  Instances of the Editor class represent a text editor that can open,
 *  edit, and save files. The editor supports cursor movement, typing,
 *  backspace, undo, and redo.
 */

#ifndef __EDITOR_H__
#define __EDITOR_H__

using namespace std; 

#include <string>
#include <vector> 
#include "TextUI.h"
#include "ActionStack.h"

class Editor {
    public: 
        Editor(string filename); 
        Editor(string filename, string logfile);
        ~Editor(); 
        void run(); 

    private: 
        void save(); 
        void quit();
        void undo();
        void redo();
        void undoAction(ActionStack::Action a);
        void redoAction(ActionStack::Action a);
        bool handleCommand();
        void handleBackspace();
        void newLine();
        void backspace();
        void leftArrow(); 
        void rightArrow();
        void upArrow();
        void downArrow(); 


        vector<string> lines; 
        string vfilename; 
        int cursorCol; 
        int cursorLine;
        TextUI ui; 
        ActionStack undoStack; 
        ActionStack redoStack; 

};


#endif
