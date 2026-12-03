all:
	gcc src/edit.c -Wall -Wextra -Wpedantic -Werror -Og -c -o obj/edit.o
	gcc src/main.c obj/edit.o -Wall -Wextra -Wpedantic -Wno-unused-result -Werror -Og -o lvledit.uba
