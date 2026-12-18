.PHONY: all

all: compile

dependency:
	sudo apt install \
		build-essential \
		libgl1-mesa-dev \
		libglu1-mesa-dev \
		mesa-common-dev \
		libglfw3-dev \
		libglew-dev > /dev/null

	echo -n "\033[32m[ + ] Checking for FSL.....!\033[39m\n"
	ls /usr/lib/libfsl.a > /dev/null && echo -n "\033[32m[ + ] FSL Already Installed\033[39m\n" || \
		(echo -n "\033[32m[ + ] Downloading Alternative!\033[39m\n"; \
		wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/libfsl.a -O build/libfsl.a &> /dev/null; \
		wget https://raw.githubusercontent.com/FlatStdlib/Stdlib/refs/heads/main/builds/x86_64/loader.o -O build/loader.o &> /dev/null; \
		echo -n "\033[32m[ + ] Downloaded\033[39m\n")

compile:
	gcc -c samsung.c -I/usr/include/python3.12 -I/usr/include/python3.12 -fno-strict-overflow -Wsign-compare -DNDEBUG -g -O2 -Wall -L/usr/lib/python3.12/config-3.12-x86_64-linux-gnu -L/usr/lib/x86_64-linux-gnu -lpython3.12 -ldl -lm -lfsl
	mv samsung.o lib/
	cp lib/samsung.o /usr/lib
	cp samsung.h /usr/include/ 
	
compile_examples:
	gcc tests/t.c lib/samsung.o -lfsl -I/usr/include/python3.12 -I/usr/include/python3.12 -fno-strict-overflow -Wsign-compare -DNDEBUG -g -O2 -Wall -L/usr/lib/python3.12/config-3.12-x86_64-linux-gnu -L/usr/lib/x86_64-linux-gnu -lpython3.12 -ldl -lm