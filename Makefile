CXXFLAGS = \
	-std=c++20\

example.exe: threadstat.h example.cpp
	g++ $(CXXFLAGS) example.cpp -o example.exe