CXX = g++
CXXFLAGS = -std=c++17

TARGET = lab2.exe

SOURCES = src/main.cpp src/Frame.cpp src/Line.cpp src/Ppm.cpp src/Vec.cpp src/Mat4.cpp
HEADERS = src/Config.h src/Frame.h src/Line.h src/Vec.h src/Mat4.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)