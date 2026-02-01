CFLAGS= -lm -Wall -pedantic -std=gnu99
all: hereiam

hereiam: hereiam.c
	gcc $(CFLAGS) hereiam.c -o hereiam
