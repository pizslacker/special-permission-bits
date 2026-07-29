special-permission-bits: special-permission-bits.c
	gcc -Wall -Wextra -O2 -o special-permission-bits special-permission-bits.c
	strip inotify-watch-dir

clean:
	rm -f special-permission-bits
