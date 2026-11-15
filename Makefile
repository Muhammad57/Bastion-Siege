# Bastion Siege build file
# Toolchain: MSYS2 UCRT64 g++ + SFML 3, run with: mingw32-make

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -Iinclude -MMD -MP
LDLIBS   := -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

SRCS   := $(wildcard src/*.cpp)
OBJS   := $(patsubst src/%.cpp,build/%.o,$(SRCS))
DEPS   := $(OBJS:.o=.d)
TARGET := build/BastionSiege.exe

# Use '>' instead of a Tab at the start of recipe lines (avoids copy/paste problems)
.RECIPEPREFIX := >

ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
RUNCMD := .\build\BastionSiege.exe
CLEANCMD := if exist build rmdir /s /q build
else
RUNCMD := ./build/BastionSiege.exe
CLEANCMD := rm -rf build
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
> $(CXX) $(OBJS) -o $@ $(LDLIBS)

build/%.o: src/%.cpp | build
> $(CXX) $(CXXFLAGS) -c $< -o $@

build:
> mkdir build

run: $(TARGET)
> $(RUNCMD)

clean:
> $(CLEANCMD)

-include $(DEPS)