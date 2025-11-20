CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc/include
LDFLAGS = 

SRC_DIR = src
BIN_DIR = bin
TARGET = $(BIN_DIR)/ascii-crush

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	$(TARGET)

clean:
	del /Q $(SRC_DIR)\*.o 2>nul || true
	del /Q $(TARGET).exe 2>nul || true

.PHONY: all clean run
