
(rule 'bake.c 'bake.o "cc -o bake.o bake.c") 

(rule 'filespot.c 'filespot.o "cc -o filespot.o filespot.c")

(rule '('bake.o 'filespot.o) 'bake "gcc -o bake bake.o filespot.o")


