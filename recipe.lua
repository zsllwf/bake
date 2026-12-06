if flag("build") or flag("b") then
    rule({ "bake.c" }, "bake.o", "gcc -c bake.c -o bake.o")
    rule({ "filespot.c" }, "filespot.o", "gcc -c filespot.c -o filespot.o")
    rule({ "bake.o", "filespot.o" }, "bake", "gcc -o bake -llua bake.o filespot.o")
elseif flag("install") or flag("i") then
    rule({ "bake" }, "/usr/local/bin/bake", "cp bake /usr/local/bin/bake")
end