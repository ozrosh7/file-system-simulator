CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g

TARGET = filesim
SRCS = main.cpp FileSystem.cpp
HEADERS = FileNode.h FileSystem.h

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)

.PHONY: clean
