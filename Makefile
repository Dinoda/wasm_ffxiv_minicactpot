SERVER=php -S localhost:8888

CC=emcc
CFLAGS=--std=c++11
EMFLAGS=-s NO_EXIT_RUNTIME=1 -s "EXPORTED_RUNTIME_METHODS=['ccall']" -s "EXPORTED_FUNCTIONS=['_free', '_malloc']"

# Leave empty to use default template
_HTML_TEMPLATE=html_template.html
HTML_TEMPLATE=$(_HTML_TEMPLATE:%=--shell-file %)

_TARGET=index.html
_SRC=grid.cpp main.cpp result.cpp score.cpp system.cpp

JS_DIR=jsapp
_JS=app.js app.css
JS=$(_JS:%=$(JS_DIR)/%)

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
	$(CC) -o $@ $^ $(CFLAGS) $(EMFLAGS) $(HTML_TEMPLATE)

$(OBJ_DIR): 
	mkdir $(OBJ_DIR)

$(BIN_DIR):
	mkdir $(BIN_DIR)

.PHONY: all build run nrun clean clear

build: $(OBJ_DIR) $(BIN_DIR) $(TARGET)

run: 
	cp $(JS) $(BIN_DIR)
	cd $(BIN_DIR) && $(SERVER)

nrun: all run

clean: 
	rm $(OBJ_DIR) -rf

clear: clean
	rm $(BIN_DIR) -rf
