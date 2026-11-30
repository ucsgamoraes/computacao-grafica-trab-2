# Makefile para compilar e executar o Xadrez 3D no Linux e macOS.
# Uso:
#   make        -> compila o executavel
#   make run    -> compila (se necessario) e executa
#   make clean  -> remove objetos e executavel

UNAME_S := $(shell uname -s)

TARGET := bin/Xadrez3D
SRCS := main.cpp $(wildcard src/*.cpp)
OBJS := $(patsubst %.cpp,obj/make/%.o,$(SRCS))
HDRS := $(wildcard include/*.h)

CXXFLAGS := -std=c++11 -Wall -Wextra -O2 -Iinclude -Ilibs/glm

ifeq ($(UNAME_S),Darwin)
    CXX := clang++
    BREW_PREFIX := $(shell brew --prefix 2>/dev/null || echo /opt/homebrew)
    CXXFLAGS += -DGL_SILENCE_DEPRECATION -I$(BREW_PREFIX)/include
    LDFLAGS := -L$(BREW_PREFIX)/lib -lglfw -lGLEW -framework OpenGL
else
    CXX := g++
    LDFLAGS := -lglfw -lGLEW -lGL
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

obj/make/%.o: %.cpp $(HDRS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -rf obj/make $(TARGET)
