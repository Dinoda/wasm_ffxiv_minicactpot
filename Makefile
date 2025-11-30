SERVER=php -S localhost:8888

CC=emcc
CFLAGS=--std=c++11

_TARGET=index.html
_SRC=grid.cpp main.cpp result.cpp score.cpp system.cpp

SRC_DIR=src
SRC=$(_SRC:%=$(SRC_DIR)/%)

OBJ_DIR=obj
OBJ=$(SRC:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

BIN_DIR=bin
TARGET=$(BIN_DIR)/$(_TARGET)

all: build

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CC) -c -o $@ $< $(CFLAGS)

$(TARGET): $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)

$(OBJ_DIR): 
	mkdir $(OBJ_DIR)

$(BIN_DIR):
	mkdir $(BIN_DIR)

.PHONY: all build nrun clean clear

build: $(OBJ_DIR) $(BIN_DIR) $(TARGET)

nrun: all
	cd $(BIN_DIR) && $(SERVER)

clean: 
	rm $(OBJ_DIR) -rf

clear: clean
	rm $(BIN_DIR) -rf
