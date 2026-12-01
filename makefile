FLAGS:= -g -O2

# No Windows (MinGW), linka estático para o .exe rodar sem as DLLs do GCC no PATH.
ifeq ($(OS),Windows_NT)
	FLAGS += -static
endif

hellomake:
	g++ main.cpp ${FLAGS} -o output;
