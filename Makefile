gccserial: main_serial.c
	gcc -fopenmp -std=c99 main_serial.c -o serial.exe

gccshared: main_shared.c
	gcc -fopenmp -std=c99 -O3 main_shared.c -o shared.exe