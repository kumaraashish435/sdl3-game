CXX = g++
CXXFLAGS = -std=c++17 -Wall \
           -I/opt/homebrew/opt/sdl3/include \
           -I/opt/homebrew/opt/sdl3_image/include

LDFLAGS = -L/opt/homebrew/opt/sdl3/lib -lSDL3 \
          -L/opt/homebrew/opt/sdl3_image/lib -lSDL3_image \
          -framework Cocoa -framework CoreVideo -framework IOKit

TARGET = main
SRC = src/main.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
