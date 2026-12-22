
CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -Isrc

SRC_SCHEDULER = src/main.cpp src/Package.cpp src/LinkedlistScheduler.cpp src/AVLTreeScheduler.cpp src/MinHeapScheduler.cpp src/Benchmark.cpp

SRC_DATASET = data_scripts/generate_dataset.cpp

all: build/scheduler.exe build/generate_dataset.exe

build:
	if not exist build mkdir build

build/scheduler.exe: $(SRC_SCHEDULER) | build
	$(CXX) $(CXXFLAGS) $^ -o $@

build/generate_dataset.exe: $(SRC_DATASET) | build
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	if exist build rmdir /s /q build

.PHONY: all clean
