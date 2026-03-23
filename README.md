
## CUDA Particle Swarm Optimization (PSO)
This project implements a high-performance Particle Swarm Optimization (PSO) algorithm using CUDA to parallelize particle updates on the GPU. It is designed to find the global minimum of various mathematical benchmark functions by simulating a population of particles moving through a multi-dimensional search space.
# Compiler and Flags
NVCC = nvcc
CXX = g++
NVCC_FLAGS = -O3 -arch=sm_30 # Adjust arch based on your GPU (e.g., sm_75, sm_80)
CXX_FLAGS = -O3 -Wall

# Target executable name
TARGET = pso_solver

# Source files
CUDA_SRC = kernel.cu
CPP_SRC = main_pso.cpp

# Object files
OBJS = kernel.o main_pso.o

# Default rule
all: $(TARGET)

# Link the object files to create the executable
$(TARGET): $(OBJS)
	$(NVCC) $(OBJS) -o $(TARGET)

# Compile CUDA source file
kernel.o: $(CUDA_SRC) kernel.h
	$(NVCC) $(NVCC_FLAGS) -c $(CUDA_SRC) -o kernel.o

# Compile C++ source file
main_pso.o: $(CPP_SRC) kernel.h
	$(CXX) $(CXX_FLAGS) -c $(CPP_SRC) -o main_pso.o

# Clean up build files
clean:
	rm -f $(OBJS) $(TARGET)

# Run the program with default parameters (example)
run: $(TARGET)
	./$(TARGET) 512 3
