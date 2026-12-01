FLAGS:= -g

.PHONY: clean hellomake

hellomake:
	@g++ main.cpp ${FLAGS} -o kmp;

clean:
	 @rm kmp;
