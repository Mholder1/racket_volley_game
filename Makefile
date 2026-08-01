CC=gcc
SCRIPT_DIR:=.
BUILD_DIR:=$(SCRIPT_DIR)/build
LIB_DIR:=$(SCRIPT_DIR)/libs/raylib

default:
	cd $(SCRIPT_DIR)
	mkdir -p $(BUILD_DIR)
	$(CC) -I$(LIB_DIR)/include/ -L$(LIB_DIR)/build/ -lraylib -o $(BUILD_DIR)/Game $(SCRIPT_DIR)/src/*.c
	
clean:
	rm -rf $(BUILD_DIR)

play: default
	$(BUILD_DIR)/Game
