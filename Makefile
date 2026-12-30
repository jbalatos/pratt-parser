CC      := gcc
CFLAGS  := -Wall -Wextra -g
DEPFLAGS = -MMD -MP

TARGET  := interp
SRCS    := base.c interp.c ast.c token.c run.c
OBJS    := $(SRCS:.c=.o)
DEPS    := $(OBJS:.o=.d)

$(TARGET): $(OBJS)
	$(CC) -lm $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

.PHONY: clean
clean:
	$(RM) $(TARGET) $(OBJS) $(DEPS)
