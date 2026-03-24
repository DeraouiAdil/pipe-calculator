CC = gcc
CFLAGS = -Wall 
EXECS = dispatch add sub mult div

all: $(EXECS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(EXECS)