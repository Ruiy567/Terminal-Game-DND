# The following just specifies some variables for "flexibility".

# Specify the C++ compiler
CXX     = g++

# Specify options to pass to the compiler. Here it sets the optimisation
# level, outputs debugging info for gdb, and C++ version to use.
CXXFLAGS = -Wall -O0 -g -std=c++17

All: all
all: main GameTesterMain

# The two executables
# The game: main.cpp + the entity classes + the introduction scene
# (the headers are listed so that main is rebuilt when one of them changes)
main: main.cpp GameEntities.o Introduction.o GameEntities.h Display.h Introduction.h
	$(CXX) $(CXXFLAGS) main.cpp GameEntities.o Introduction.o -o main

GameTesterMain: GameTesterMain.cpp GameEntities.o GameTester.o
	$(CXX) $(CXXFLAGS) GameTesterMain.cpp GameEntities.o GameTester.o -o GameTesterMain

# The -c command produces the object file
GameEntities.o: GameEntities.cpp GameEntities.h
	$(CXX) $(CXXFLAGS) -c GameEntities.cpp -o GameEntities.o

GameTester.o: GameTester.cpp GameTester.h GameEntities.h
	$(CXX) $(CXXFLAGS) -c GameTester.cpp -o GameTester.o

Introduction.o: Introduction.cpp Introduction.h Display.h
	$(CXX) $(CXXFLAGS) -c Introduction.cpp -o Introduction.o

# Some cleanup functions, invoked by typing "make clean" or "make deepclean"
deepclean:
	rm -f *~ *.o GameTesterMain main *.stackdump

clean:
	rm -f *.o GameTesterMain main

