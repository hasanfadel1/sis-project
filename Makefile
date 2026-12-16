CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude
LDFLAGS := -lpqxx -lpq

BUILD_DIR := build
TARGET := $(BUILD_DIR)/sis_app
SRCS := src/main.cpp src/db.cpp src/student_repo.cpp

.PHONY: all clean test

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SRCS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: test
test: $(TARGET)
	g++ $(CXXFLAGS) tests/unit_tests.cpp $(LDFLAGS) -o $(BUILD_DIR)/unit_tests
	./$(BUILD_DIR)/unit_tests
	g++ $(CXXFLAGS) tests/integration_crud_test.cpp src/db.cpp src/student_repo.cpp $(LDFLAGS) -o $(BUILD_DIR)/integration_crud_test
	./$(BUILD_DIR)/integration_crud_test
