# bake v1.2

## Build systems build systems and build artifacts are built artifacts by building artifacts, those are facts!
bake is meant to bake itself, but to have the first iteration you need to bootstrap, with your favorite compiler:

```gcc -o bake bake.c filespot.c -llua```

This will build the first iteration.
You may now bakeception:
```./bake```

This will rebuild, and do it properly with object files.
You can now run: ```./bake i``` or ```./bake install```

This will install to ```/usr/local/bin```.

You can now enjoy using lua files as a replacement to makefiles.

## bake-cakes bake cakes
Make sure not to overbake, or your cpu could break :P