CXX      = clang++
CXXFLAGS = -g3 -Wall -Wextra -Wpedantic -Wshadow
LDFLAGS  = -g3 -lncurses

typewriter: main.o Editor.o ActionStack.o TextUI.o
	$(CXX) $(LDFLAGS) -o typewriter main.o Editor.o ActionStack.o TextUI.o

main.o: main.cpp Editor.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Editor.o: Editor.cpp Editor.h ActionStack.h TextUI.h
	$(CXX) $(CXXFLAGS) -c Editor.cpp

ActionStack.o: ActionStack.cpp ActionStack.h
	$(CXX) $(CXXFLAGS) -c ActionStack.cpp

unit_test: unit_test_driver.o ActionStack.o
	$(CXX) $(CXXFLAGS) -o unit_test unit_test_driver.o ActionStack.o
