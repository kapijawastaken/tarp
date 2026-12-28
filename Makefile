CFLAGS=-std=gnu23 -o tarp -lcurl -lbz2 -Wall -Wextra -Wpedantic

clang:
	clang ./main.c ./commands/*.c $(CFLAGS)
gcc:
	gcc ./main.c ./commands/*.c $(CFLAGS)
clean:
	rm tarp
install:
	mv tarp /usr/local/bin/
	mkdir -p /etc/tarp
	cp -n config/mirrors /etc/tarp/
