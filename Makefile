CXX = clang++
CPPFLAGS = -Iinclude -I/opt/homebrew/include
CXXFLAGS = -std=c++17 -g
LDFLAGS = -L/opt/homebrew/lib
LDLIBS = -lglfw -framework OpenGL

TARGET = zpg
BUILD_DIR = build
SOURCES = $(wildcard src/*.cpp)
OBJECTS = $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
DEPENDENCIES = $(OBJECTS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS) Makefile
	$(CXX) $(CXXFLAGS) $(OBJECTS) $(LDFLAGS) $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: src/%.cpp Makefile | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(RM) -r $(BUILD_DIR) $(TARGET) $(TARGET).dSYM

-include $(DEPENDENCIES)
