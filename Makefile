CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I.
TARGET = laba1
SOURCES = main.cpp \
          array/array.cpp \
          linked_list/linked_list.cpp \
          doubly_linked_list/doubly_linked_list.cpp \
          stack/stack.cpp \
          queue/queue.cpp \
          tree/tree.cpp

OBJS = $(SOURCES:.cpp=.o)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: clean
