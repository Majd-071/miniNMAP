CXX = g++
CXXFLAGS = -Wall -O3 -pthread
TARGET = mininmap

all: $(TARGET)

$(TARGET): main.cpp PortScanner.cpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.cpp PortScanner.cpp

clean:
	rm -f $(TARGET)
