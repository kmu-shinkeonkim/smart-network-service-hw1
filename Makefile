CXX = g++
CXXFLAGS = -Wall

PROGRAMS = \
	server server \
	main main

all: $(PROGRAMS)

clean:
	rm -f $(PROGRAMS)

run: all
	./server &
	sleep 1
	./main
	make clean
	make kill_server

run_server: all
	./server

run_client: all
	./main

kill_server:
	kill -9 $$(lsof -t -i:9000)