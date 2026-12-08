CXX = clang++
CPPFLAGS = -Iinclude -I/opt/homebrew/include
CXXFLAGS = -std=c++17 -g
LDFLAGS = -L/opt/homebrew/lib
LDLIBS = -lglfw -framework OpenGL

TARGET = zpg
SOURCES = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.h include/*.hpp include/include/*.h Models/*.h *.h)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) -r $(TARGET) $(TARGET).dSYM
