mkdir -p build/

gcc -Iinclude -Wall -Wextra -c src/main.c -o build/main.o
gcc -Iinclude -Wall -Wextra -c src/code.c -o build/code.o
gcc -Iinclude -Wall -Wextra -c src/symbol.c -o build/symbol.o
gcc -Iinclude -Wall -Wextra -c src/assembler.c -o build/assembler.o
gcc -Iinclude -Wall -Wextra -c src/error.c -o build/error.o
gcc -Iinclude -Wall -Wextra -c src/parser.c -o build/parser.o

gcc build/*.o -o assembler
