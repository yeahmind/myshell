.DEFAULT_GOAL = asd

WORK_DIR = $(shell pwd)
BUILD_DIR = $(WORK_DIR)/build

CC = gcc
INCLUDE = -I$(WORK_DIR)/include
CFLAGS = -Wall -Werror -g -MMD $(INCLUDE)

SRCS = $(wildcard src/*.c)
OBJS = $(SRCS:src/%.c=$(BUILD_DIR)/%.o)


# asd : $(BUILD_DIR)/asd
$(BUILD_DIR)/asd : $(OBJS)
	@echo "  + GCC $<"
	@$(CC) $(CFLAGS) -o $(@) $(OBJS)

$(BUILD_DIR)/%.o: src/%.c
	@echo "  + mkdir $(BUILD_DIR)"
	@mkdir -p $(dir $(@))	
	@$(CC) $(CFLAGS) -c $(<) -o $(@)

-include $(OBJS:.o=.d)


.PHONY = clean
clean:
	@echo "  + CLEAN $(OBJS)"
	@rm -rf $(BUILD_DIR)

.PHONY = print
print:
	@echo "  + PRINT $(OBJS)"