CXX = g++
CXXFLAGS = -WALL -03 -pthread
TARGET = mininmap

all: $(TARGET)

$(TARGET): main.cpp PortScanner.cpp
	$(CXX) $(CXXFLAGS) -O $(TARGET) main.cpp PortScanner.cpp

clean:
	rm -f $(TARGET)
