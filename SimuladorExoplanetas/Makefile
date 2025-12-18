CXX = g++
CXXFLAGS = -O3 -Wall -shared -std=c++11 -fPIC
LDFLAGS = `python3-config --ldflags`
TARGET = motor_exoplaneta`python3-config --extension-suffix`
PYBIND_INC = $(shell python3 -m pybind11 --includes)

all: $(TARGET)

$(TARGET): interface.cpp motor_neural.hpp fisica_exoplanetaria.hpp
	$(CXX) $(CXXFLAGS) $(PYBIND_INC) interface.cpp -o $(TARGET) $(LDFLAGS)

clean:
	rm -f motor_exoplaneta*.so
