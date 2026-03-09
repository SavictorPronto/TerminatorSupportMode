CXX = g++
TARGET = my_program

BUILD_DIR = build
SRC_DIR   = src
INC_DIR   = include

SRC = $(wildcard $(SRC_DIR)/*.cpp)
OBJ = $(SRC:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)



CXXFLAGS = -Wall -std=c++11
CPPFLAGS  = -I$(INC_DIR)

LIBS = -lcurl


all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(TARGET) $(BUILD_DIR)

