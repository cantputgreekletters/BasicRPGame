main:
	gcc src/main.c -Iincl -lraylib -omain.out
	gcc src/level_editor.c -Iincl -lraylib -olvl.out
debug:
	gcc src/main.c -Iincl -lraylib -DDEBUG_MODE_ -odebug.out
	gcc src/level_editor.c -Iincl -lraylib -DDEBUG_MODE_ -olvldebug.out