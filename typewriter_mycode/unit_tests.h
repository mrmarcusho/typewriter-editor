/*
 *  unit_tests.h
 *  Marcus Ho
 *  Feb 2026
 *
 *  CS 15 Proj 2: Typewriter
 *
 *  Unit tests for ActionStack class.
 */
#include <cassert>
#include <stdexcept>
#include "ActionStack.h"

/*
 * name:      test_default_constructor
 * purpose:   test that default constructor creates an empty stack
 */
void test_default_constructor() {
    ActionStack s;
    assert(s.isEmpty() == true);
    assert(s.size() == 0);
}

/*
 * name:      test_isEmpty_true
 * purpose:   test that isEmpty returns true on a new stack
 */
void test_isEmpty_true() {
    ActionStack s;
    assert(s.isEmpty());
}

/*
 * name:      test_isEmpty_false
 * purpose:   test that isEmpty returns false after pushing an element
 */
void test_isEmpty_false() {
    ActionStack s;
    s.push('a', false, 0, 0);
    assert(s.isEmpty() == false);
}

/*
 * name:      test_size_empty
 * purpose:   test that size returns 0 for an empty stack
 */
void test_size_empty() {
    ActionStack s;
    assert(s.size() == 0);
}

/*
 * name:      test_size_after_push
 * purpose:   test that size increases after pushing elements
 */
void test_size_after_push() {
    ActionStack s;
    s.push('a', false, 0, 0);
    assert(s.size() == 1);
    s.push('b', false, 0, 1);
    assert(s.size() == 2);
    s.push('c', false, 0, 2);
    assert(s.size() == 3);
}

/*
 * name:      test_size_after_pop
 * purpose:   test that size decreases after popping elements
 */
void test_size_after_pop() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.push('b', false, 0, 1);
    s.pop();
    assert(s.size() == 1);
    s.pop();
    assert(s.size() == 0);
}

/*
 * name:      test_push_action_overload
 * purpose:   test pushing an Action struct directly onto the stack
 */
void test_push_action_overload() {
    ActionStack s;
    ActionStack::Action a;
    a.character = 'x';
    a.deleted = false;
    a.line = 3;
    a.column = 5;
    s.push(a);
    assert(s.size() == 1);
    assert(s.top().character == 'x');
    assert(s.top().deleted == false);
    assert(s.top().line == 3);
    assert(s.top().column == 5);
}

/*
 * name:      test_push_params_overload
 * purpose:   test pushing with individual parameters
 */
void test_push_params_overload() {
    ActionStack s;
    s.push('y', true, 2, 7);
    assert(s.size() == 1);
    assert(s.top().character == 'y');
    assert(s.top().deleted == true);
    assert(s.top().line == 2);
    assert(s.top().column == 7);
}

/*
 * name:      test_top_single
 * purpose:   test that top returns the only element on the stack
 */
void test_top_single() {
    ActionStack s;
    s.push('a', false, 0, 0);
    ActionStack::Action a = s.top();
    assert(a.character == 'a');
    assert(a.deleted == false);
    assert(a.line == 0);
    assert(a.column == 0);
}

/*
 * name:      test_top_multiple
 * purpose:   test that top returns the most recently pushed element
 */
void test_top_multiple() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.push('b', false, 0, 1);
    s.push('c', false, 0, 2);
    assert(s.top().character == 'c');
}

/*
 * name:      test_top_does_not_remove
 * purpose:   test that top does not remove the element from the stack
 */
void test_top_does_not_remove() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.top();
    s.top();
    assert(s.size() == 1);
    assert(s.top().character == 'a');
}

/*
 * name:      test_top_empty_throws
 * purpose:   test that top throws runtime_error on an empty stack
 */
void test_top_empty_throws() {
    ActionStack s;
    bool threw_exception = false;
    try {
        s.top();
    } catch (std::runtime_error &e) {
        threw_exception = true;
        assert(std::string(e.what()) == "empty_stack");
    }
    assert(threw_exception);
}

/*
 * name:      test_pop_single
 * purpose:   test that popping the only element makes the stack empty
 */
void test_pop_single() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.pop();
    assert(s.isEmpty() == true);
    assert(s.size() == 0);
}

/*
 * name:      test_pop_multiple
 * purpose:   test that pop removes elements in LIFO order
 */
void test_pop_multiple() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.push('b', false, 0, 1);
    s.push('c', false, 0, 2);
    s.pop();
    assert(s.top().character == 'b');
    s.pop();
    assert(s.top().character == 'a');
    s.pop();
    assert(s.isEmpty());
}

/*
 * name:      test_pop_empty_throws
 * purpose:   test that pop throws runtime_error on an empty stack
 */
void test_pop_empty_throws() {
    ActionStack s;
    bool threw_exception = false;
    try {
        s.pop();
    } catch (std::runtime_error &e) {
        threw_exception = true;
        assert(std::string(e.what()) == "empty_stack");
    }
    assert(threw_exception);
}

/*
 * name:      test_clear_multiple
 * purpose:   test that clear removes all elements from the stack
 */
void test_clear_multiple() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.push('b', false, 0, 1);
    s.push('c', false, 0, 2);
    s.clear();
    assert(s.isEmpty() == true);
    assert(s.size() == 0);
}

/*
 * name:      test_clear_empty
 * purpose:   test that clear on an empty stack does not throw an error
 */
void test_clear_empty() {
    ActionStack s;
    s.clear();
    assert(s.isEmpty() == true);
    assert(s.size() == 0);
}

/*
 * name:      test_clear_then_use
 * purpose:   test that the stack can be reused after clearing
 */
void test_clear_then_use() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.push('b', false, 0, 1);
    s.clear();
    s.push('x', true, 1, 3);
    assert(s.size() == 1);
    assert(s.top().character == 'x');
    assert(s.top().deleted == true);
}

/*
 * name:      test_push_pop_push
 * purpose:   test interleaving push and pop operations
 */
void test_push_pop_push() {
    ActionStack s;
    s.push('a', false, 0, 0);
    s.push('b', false, 0, 1);
    s.pop();
    s.push('c', false, 0, 2);
    assert(s.size() == 2);
    assert(s.top().character == 'c');
    s.pop();
    assert(s.top().character == 'a');
}

/*
 * name:      test_destructor_empty
 * purpose:   test that destructor works on an empty stack without crashing
 */
void test_destructor_empty() {
    ActionStack s;
}
