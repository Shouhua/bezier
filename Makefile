RAYLIB_CFLAGS=$(shell pkg-config raylib --cflags)
RAYLIB_LIBS=$(shell pkg-config raylib --libs)

IMGUI_SRC=$(wildcard third_party/imgui/*.cpp)
IMGUI_BACKEND_SRC=third_party/rlImGui/rlImGui.cpp
IMGUI_INCLUDES=-I ./third_party/rlImGui -I ./third_party/imgui/

main: src/main.c build
	g++ -o build/$@ $< $(IMGUI_SRC) $(IMGUI_BACKEND_SRC) $(RAYLIB_CFLAGS) $(IMGUI_INCLUDES) $(RAYLIB_LIBS)

run: main
	./build/main

build:
	mkdir -p build

clear:
	rm -rf build
