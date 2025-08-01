# list of sources
SRC  = main.c
SRC += utils/src/tpool.c

# libraries
LIBS = -lpthread

all: $(SRC)
	cc -I. -g3 -Ofast -Wall -Wextra $(SRC) -o main $(LIBS)


clean:
	rm *.o