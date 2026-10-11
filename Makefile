# Linux build for the CSOPESY Desktop-Style OS Mockup
# Requires: g++, make, pkg-config, glfw (e.g. `sudo pacman -S glfw` / `sudo apt install libglfw3-dev`)

CXX      := g++
CXXFLAGS := -std=c++17 -g -Wall -MMD -MP \
            -Isrc -Idependencies/stb -Idependencies/imgui -Idependencies/imgui/backends \
            $(shell pkg-config --cflags glfw3)
LDLIBS   := $(shell pkg-config --libs glfw3) -lGL

BUILD := build
TARGET := bin/app

SRCS := src/main.cpp src/core/TextureLoader.cpp src/views/DesktopView.cpp src/views/TaskbarView.cpp src/views/BootView.cpp src/views/BiosView.cpp \
        src/views/NotepadView.cpp src/views/TaskManagerView.cpp src/views/CalculatorView.cpp src/views/PaintView.cpp \
        dependencies/imgui/imgui.cpp dependencies/imgui/imgui_draw.cpp \
        dependencies/imgui/imgui_tables.cpp dependencies/imgui/imgui_widgets.cpp \
        dependencies/imgui/imgui_demo.cpp \
        dependencies/imgui/backends/imgui_impl_glfw.cpp \
        dependencies/imgui/backends/imgui_impl_opengl3.cpp
OBJS := $(SRCS:%.cpp=$(BUILD)/%.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $^ $(LDLIBS) -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# main.cpp finds assets/ from either the project root or bin/
run: $(TARGET)
	./bin/app

clean:
	rm -rf $(BUILD) $(TARGET)

-include $(OBJS:.o=.d)
