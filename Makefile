# Компилятор и базовые флаги
CXX = g++
CXXFLAGS = -std=c++11 -Wall

# Название итогового исполняемого файла
TARGET = terminal

# Исходники
SRC = main.cpp

# То самое правило "make all", которое требует преподаватель
all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

# Правило для очистки скомпилированных файлов (хороший тон)
clean:
	rm -f $(TARGET)