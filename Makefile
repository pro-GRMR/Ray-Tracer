CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -MMD -MP

LIB = shapes.o scene.o ray_project1.o
BINS = main project_test scene_test

all: main

main: main.o $(LIB)
project_test: project_test.o ray_project1.o
scene_test: test.o $(LIB)
$(BINS):
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

test: project_test scene_test
	./project_test
	./scene_test

clean:
	rm -f *.o *.d $(BINS)

.PHONY: all test clean

# Rebuild when a header changes
-include $(wildcard *.d)
