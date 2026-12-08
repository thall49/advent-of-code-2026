CXX := clang++
CXXFLAGS := -std=c++23 -Wall -Wextra -O2

SOURCES := $(shell find day* -name '*.cpp')
TARGETS := $(SOURCES:.cpp=)

all: $(TARGETS)

%: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	find day* -type f -perm +111 -delete

.PHONY: all clean