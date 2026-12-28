clang:
	clang -std=gnu23 -o tarp ./main.c ./commands/*.c -lcurl -lbz2 -Wall -Wextra -Wpedantic
gcc:
	gcc -std=gnu23 -o tarp ./main.c ./commands/*.c -lcurl -lbz2 -Wall -Wextra -Wpedantic
clean:
	rm tarp
install:
	mv tarp /usr/local/bin/
	mkdir -p /etc/tarp
	cp -n config/mirrors /etc/tarp/
