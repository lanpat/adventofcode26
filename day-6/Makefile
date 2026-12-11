CC = clang++

app: main.o
	$(CC) -Wc++17-extensions -o $@ $^

main.o: main.cpp
	$(CC) -Wc++17-extensions -c $<

clean:
	rm -rf main.o
