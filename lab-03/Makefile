CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2 -pthread
TARGET = matrix
SOURCES = main.cpp AppManager.cpp Line.cpp Explosion.cpp Figure.cpp Symbol.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

help:
	@echo "Доступные команды:"
	@echo "  make        - собрать программу"
	@echo "  make clean  - удалить скомпилированные файлы"
	@echo "  make run    - собрать и запустить программу"
	@echo "  make help   - показать эту справку"

.PHONY: all clean run help
