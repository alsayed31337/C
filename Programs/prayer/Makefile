mainDebug:
	gcc -o main main.c lib/*.c -Wall -Werror -lm -lcurl `pkg-config --libs --cflags gtk+-3.0 ayatana-appindicator3-1`
mainProd:
	gcc -O3 main.c -o main