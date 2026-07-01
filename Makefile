CC = gcc
CFLAGS = -Wall -Wextra -g -I./src/libs -D_DEFAULT_SOURCE
LDFLAGS =
LDLIBS = -lssl -lcrypto

SRC_DIR = src
BUILD_DIR = build
LIB_DIR = src/libs
CLIENT_DIR = $(SRC_DIR)/client
SERVER_DIR = $(SRC_DIR)/server

CLIENT_SRCS := $(wildcard $(CLIENT_DIR)/**/*.c $(CLIENT_DIR)/**/*/*.c)
SERVER_SRCS := $(wildcard $(SERVER_DIR)/**/*.c $(SERVER_DIR)/*.c)
COMMON_SRCS := $(wildcard $(LIB_DIR)/**/*.c $(LIB_DIR)/**/*/*.c)


CLIENT_OBJS = $(CLIENT_SRCS:%.c=$(BUILD_DIR)/%.o)

SERVER_OBJS = $(SERVER_SRCS:%.c=$(BUILD_DIR)/%.o)

COMMON_OBJS = $(COMMON_SRCS:%.c=$(BUILD_DIR)/%.o)

INCLUDES = -I$(LIB_DIR)/common \
           -I$(LIB_DIR)/logger \
           -I$(LIB_DIR)/hashtable \
           -I$(LIB_DIR)/json \
		   -I$(LIB_DIR)/crypto \
           -I$(LIB_DIR)/network \
           -I$(CLIENT_DIR)/core \
           -I$(CLIENT_DIR)/io/ \
           -I$(CLIENT_DIR)/console/ \
           -I$(SERVER_DIR)/core \
           -I$(SERVER_DIR)/analyzer


TARGETS = $(BUILD_DIR)/analyzer_server $(BUILD_DIR)/analyzer_client


all: $(TARGETS)

$(BUILD_DIR)/analyzer_server: $(SERVER_OBJS) $(COMMON_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/analyzer_client: $(CLIENT_OBJS) $(COMMON_OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

rebuild: clean all

clean:
	rm -rf $(BUILD_DIR)/*
	