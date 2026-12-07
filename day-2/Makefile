CC = clang++

app: main.o
	$(CC) -o $@ $^

main.o: main.cpp
	$(CC) -c $<

clean:
	rm -rf main.o
