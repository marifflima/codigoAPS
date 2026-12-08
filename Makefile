CXX      := g++
CXXFLAGS := -std=c++20

SRC      := main.cpp
DEPS     := Managers.cpp DAOs.cpp atributos.cpp

ifeq ($(OS),Windows_NT)
  TARGET := imobiliaria.exe
  ifdef MSYSTEM
    RUN   := ./$(TARGET)
    CLEAN := rm -f $(TARGET)
  else
    RUN   := $(TARGET)
    CLEAN := if exist $(TARGET) del /Q $(TARGET)
  endif
else
  TARGET := imobiliaria
  RUN    := ./$(TARGET)
  CLEAN  := rm -f $(TARGET)
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC) $(DEPS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	$(RUN)

clean:
	$(CLEAN)
