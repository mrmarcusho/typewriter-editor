/*
 *  ActionStack.cpp
 *  Marcus Ho
 *  feb 23 2026
 *
 *  CS 15 Typewriter
 *
 *  Implementation of the ActionStack class, a stack data structure
 *  that stores Action instances representing user edits (character
 *  insertions and deletions). Used by the Editor class to support
 *  undo and redo functionality.
 */

#include "ActionStack.h"

/*
 * name: ActionStack()
 * purpose: Constructor that initializes an empty ActionStack
 * arguments: none
 * returns: none
 * effects: Creates an empty stack with no elements
 */
ActionStack::ActionStack() {}

/*
 * name: ~ActionStack()
 * purpose: Destructor that frees any resources used by the ActionStack
 * arguments: none
 * returns: none
 * effects: Cleans up the stack; vector handles its own memory
 */
ActionStack::~ActionStack() {}

/*
 * name: isEmpty()
 * purpose: Checks whether the stack contains any elements
 * arguments: none
 * returns: bool - true if the stack is empty, false otherwise
 * effects: none
 */
bool ActionStack::isEmpty() const {
    return (actions.size() == 0); 
}

/*
 * name: size()
 * purpose: Returns the number of elements currently on the stack
 * arguments: none
 * returns: int - the number of Action elements on the stack
 * effects: none
 */
int ActionStack::size() const {
    return actions.size(); 
}

/*
 * name: top()
 * purpose: Returns the top element of the stack without removing it
 * arguments: none
 * returns: Action - the most recently pushed Action on the stack
 * effects: Throws std::runtime_error("empty_stack") if the stack
 *          is empty
 */
ActionStack::Action ActionStack::top() const {
    if (actions.size() == 0) {
        throw std::runtime_error("empty_stack");
    }

    return actions.back();
}

/*
 * name: pop()
 * purpose: Removes the top element from the stack
 * arguments: none
 * returns: none
 * effects: Removes the most recently pushed Action from the stack;
 *          throws std::runtime_error("empty_stack") if the stack
 *          is empty
 */
void ActionStack::pop() {
    if (actions.size() == 0) {
        throw std::runtime_error("empty_stack");
    }

    actions.pop_back(); 
}

/*
 * name: push(Action elem)
 * purpose: Pushes a given Action element onto the top of the stack
 * arguments: Action elem - the Action instance to push onto the stack
 * returns: none
 * effects: Adds elem to the top of the stack, increasing size by 1
 */
void ActionStack::push(Action elem) {
    actions.push_back(elem); 
}

/*
 * name: push(char c, bool was_delete, size_t line, size_t column)
 * purpose: Creates an Action from the given arguments and pushes it
 *          onto the top of the stack
 * arguments: char c - the character that was entered or deleted
 *            bool was_delete - true if the character was deleted,
 *                              false if it was entered
 *            size_t line - the line where the action occurred
 *            size_t column - the column where the action occurred
 * returns: none
 * effects: Creates a new Action and adds it to the top of the stack,
 *          increasing size by 1
 */
void ActionStack::push(char c, bool was_delete, size_t line, size_t column) {
    Action a; 
    a.character = c; 
    a.deleted = was_delete; 
    a.column = column; 
    a.line = line; 

    actions.push_back(a); 
}

/*
 * name: clear()
 * purpose: Removes all elements from the stack
 * arguments: none
 * returns: none
 * effects: Empties the stack; no error is thrown if the stack is
 *          already empty
 */
void ActionStack::clear() {
    actions.clear(); 
}


