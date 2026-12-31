CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -pthread -MMD -MP

main: main.o shapes.o scene.o geometry.o
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o *.d output.png output.ppm main

.PHONY: clean

# Rebuild when a header changes
-include $(wildcard *.d)