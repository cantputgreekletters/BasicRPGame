main:
	gcc src/main.c -Iincl -lraylib -omain.out

debug:
	gcc src/main.c -Iincl -lraylib -DDEBUG_MODE_ -odebug.out
