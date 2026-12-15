CC := cc

CFLAGS := -std=c17 -Wall -Wextra -Werror -g -fsanitize=address,undefined

OUTDIR := build

SRCS := $(wildcard *.c)
BINS := $(SRCS:.c=)
OBJS := $(addprefix $(OUTDIR)/, $(BINS))

.PHONY: all clean $(BINS)

all: $(OBJS)

$(BINS): %: $(OUTDIR)/%

$(OBJS): $(OUTDIR)/%: %.c | $(OUTDIR)
	$(CC) $(CFLAGS) $< -o $@

$(OUTDIR):
	mkdir -p $@

clean:
	rm -rf $(OUTDIR)
