CC = clang++
CXXFLAGS = -std=c++17 -g -O0 -fsanitize=address,undefined
LDFLAGS = -fsanitize=address,undefined

app: main.o
	$(CC) $(LDFLAGS) -o $@ $^

main.o: main.cpp
	$(CC) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf main.o
