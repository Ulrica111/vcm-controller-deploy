# Makefile for libcontroller.a
# 用法:
#   make              -- 编译生成 libcontroller.a
#   make clean        -- 清理中间文件
#   make test         -- 编译并运行测试程序 (需要 test_controller.c)
#
# 交叉编译示例 (ARM Cortex-A):
#   make CC=arm-none-eabi-gcc AR=arm-none-eabi-ar \
#        CFLAGS_EXTRA="-mcpu=cortex-a53 -mfpu=neon-fp-armv8 -mfloat-abi=hard"

CC      ?= gcc
AR      ?= ar
CFLAGS  = -O2 -Wall -Wextra -std=c99 -ffunction-sections -fdata-sections \
          -I. $(CFLAGS_EXTRA)

LIB     = libcontroller.a
OBJS    = libcontroller.o

.PHONY: all clean test

all: $(LIB)

$(LIB): $(OBJS)
	$(AR) rcs $@ $^
	@echo "Built: $@"

libcontroller.o: libcontroller.c libcontroller.h model_weights.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(LIB)

test: $(LIB) test_controller.c
	$(CC) $(CFLAGS) test_controller.c -L. -lcontroller -lm -o test_controller
	./test_controller
