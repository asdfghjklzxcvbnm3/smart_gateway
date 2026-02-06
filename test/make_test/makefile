test :=main.c make_test.c 
test+= make_test.h

main : $(test)
	 gcc -o main main.c make_test.c
	./main
	

.PHONY: clean
clean:
	-rm a
	-rm b
	-rm c
	-rm main

