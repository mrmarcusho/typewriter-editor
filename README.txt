/**********************************************************
* Project 2: Typewriter
* CS 15
* README
* Marcus Ho
*
*********************************************************/

A) Title and Name:
   Project 2: Typewriter
   By: Marcus Ho

B) Purpose:
   Typewriter is a terminal-based text editor that allows users to open,
   edit, and save text files. It supports typing, cursor movement, 
   newline insertion, backspace, undo, redo, and saving. 
   An optional log file can be provided to record keystrokes for testing and 
   debugging.

C) Acknowledgments:
   CS 15 staff for the starter files. 

D) Files Provided:
   main.cpp         - Driver for the Typewriter program. Parses command-line
                      arguments and creates and runs an Editor instance.
   Editor.h         - Interface for the Editor class. Defines public and
                      private member functions and data members for the
                      text editor.
   Editor.cpp       - Implementation of the Editor class. Contains the main
                      editing loop and all editing operations including
                      cursor movement, undo/redo, saving, and quitting.
   ActionStack.h    - Interface for the ActionStack class. Defines the
                      Action struct and public member functions for the
                      stack.
   ActionStack.cpp  - Implementation of the ActionStack class. Contains
                      definitions for the constructor, destructor, isEmpty,
                      size, top, pop, push (two overloads), and clear.
   TextUI.h         - Interface for the TextUI class (provided). Handles
                      terminal rendering, user input, and log mode.
   unit_tests.h     - Unit tests for the ActionStack class. Tests all
                      public member functions including edge cases such as
                      calling top/pop on an empty stack.
   Makefile         - Build rules for compiling the typewriter program and
                      unit tests.

E) How to Compile and Run:
   Compile the program:
       make typewriter
   Run the program:
       ./typewriter <textFile>
       ./typewriter <textFile> <logFile>
   Compile and run unit tests:
       unit_test

F) Architectural Overview:
   The program is organized into three main classes. The Editor class is
   the core of the program and manages the document state (a vector of
   strings representing lines), cursor position, and the main input loop.
   It delegates all terminal rendering and user input to the TextUI class,
   which handles ncurses-based display, scrolling, and log mode. The Editor
   uses two ActionStack instances (one for undo, one for redo) to track
   user edits. Each edit is recorded as an Action struct containing the
   character, whether it was a deletion, and its line/column position.
   The main driver simply parses arguments and hands control to the Editor.

   Data Structures and Algorithms:
   The primary ADT is the Stack, which supports push, pop, and top
   operations and enforces last-in-first-out (LIFO) ordering. This is
   ideal for undo/redo because the most recent edit should always be
   undone first. The ActionStack class implements this stack using a
   std::vector as the underlying data structure. A vector was chosen
   over a linked list because it provides O(1) push_back and
   pop_back, O(1) access to the last element
   with back(), and does not require manual memory
   management.

   Two other situations where a stack could be used:
   1. Reversing a string: each character is pushed onto a stack, then
      popped off one by one to produce the reversed string.
   2. Back button in a web browser: each visited page is pushed onto a
      stack, and pressing back pops the most recent page.

   An interesting algorithm is the undo/redo algorithm. When the user undoes, 
   we pop the most recent action and reverse it.
   We keep going as long as the next action is the same type, 
   stopping at newlines. This way an undo feels like it removes a whole word 
   instead of one character. Each undone action gets pushed onto the redo stack 
   so it can be reapplied.

H) Testing:
   The ActionStack class was tested using unit testing
   unit_tests.h. Each public member function was
   tested for both normal usage and edge cases. This includes verifying
   that push, pop, top, size, isEmpty, and clear behave correctly under
   typical conditions, as well as ensuring that top and pop throw
   std::runtime_error("empty_stack") when called on an empty stack.

   The full editor was tested by running typewriter with a log file and
   comparing the output against the reference implementation using diff
   testing. Test cases covered typing, backspace at various positions,
   newline insertion, cursor movement with line wrapping, and undo/redo
   of insertions, deletions, and newlines.

I) Hours Spent:
   15 hours 
