# Сборка: make            (по умолчанию g++)
#         make CXX=clang++
#         make run / make clean

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
TARGET   := arkanoid3d

SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))

# GLFW ищем через pkg-config, если его нет - берем библиотеку по имени
GLFW_CFLAGS := $(shell pkg-config --cflags glfw3 2>/dev/null)
GLFW_LIBS   := $(shell pkg-config --libs glfw3 2>/dev/null)

ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    ifeq ($(GLFW_LIBS),)
        GLFW_LIBS := -lglfw3 -lgdi32
    endif
else
    ifeq ($(GLFW_LIBS),)
        GLFW_LIBS := -lglfw
    endif
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS) $(GLFW_LIBS)

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) $(GLFW_CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)

-include $(OBJ:.o=.d)

.PHONY: all run clean
