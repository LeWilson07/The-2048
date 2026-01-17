CC = gcc
CFLAGS = -Wall -Wextra -Werror -Wno-unused-parameter -pthread

SRC_DIR = src
OBJ_DIR = build
BIN_DIR = bin

COMMON_SRC = utils.c
COMMON_OBJ = $(OBJ_DIR)/utils.o $(OBJ_DIR)/game.o

all: $(BIN_DIR)/main $(BIN_DIR)/2048 $(BIN_DIR)/affichage

$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/main: $(OBJ_DIR)/main.o $(COMMON_OBJ) | $(BIN_DIR)
	$(CC) $^ -o $@ -lpthread

$(BIN_DIR)/2048: $(OBJ_DIR)/2048.o $(COMMON_OBJ) | $(BIN_DIR)
	$(CC) $^ -o $@ -lpthread

$(BIN_DIR)/affichage: $(OBJ_DIR)/affichage.o $(COMMON_OBJ) | $(BIN_DIR)
	$(CC) $^ -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

re: clean all

run: all
	./$(BIN_DIR)/main
