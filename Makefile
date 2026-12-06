CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -Iinclude

SRC = src/grafo.cpp src/leitura.cpp src/verificador.cpp src/guloso.cpp src/main.cpp
TARGET = arvore

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(TARGET) resultados.csv

.PHONY: all clean teste

teste: tests/teste_verificador.cpp src/grafo.cpp src/verificador.cpp
	$(CXX) $(CXXFLAGS) $^ -o teste_verificador
	./teste_verificador