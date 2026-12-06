
#include "filespot.h"

#include <stdlib.h>
#include <stdio.h>
#include <lua.h>
#include <lualib.h>
#include <lauxlib.h>
#include <string.h>
#include <sys/stat.h>

nodes_t nodes = {0};
const char* flag = "build";

void addrule(char **paths, int path_count,
             const char *target, const char *command) {

    node_t *new_nodes = realloc(
        nodes.nodes,
        (nodes.count + 1) * sizeof(node_t)
    );

    if (!new_nodes) {
        perror("realloc");
        exit(EXIT_FAILURE);
    }

    nodes.nodes = new_nodes;

    make_node(&nodes.nodes[nodes.count],
              target, command,
              paths, path_count);

    nodes.count++;
}

int lua_addrule(lua_State *L) {
    int path_count = luaL_len(L, 1);
    char **paths = malloc(path_count * sizeof(char *));

    if (!paths && path_count > 0) {
        perror("malloc");
        return luaL_error(L, "out of memory");
    }

    for (int i = 0; i < path_count; i++) {
        lua_rawgeti(L, 1, i + 1);
        paths[i] = strdup(luaL_checkstring(L, -1));
        lua_pop(L, 1);

        if (!paths[i]) {
            perror("strdup");
            return luaL_error(L, "out of memory");
        }
    }

    const char *target = luaL_checkstring(L, 2);
    const char *command = luaL_checkstring(L, 3);

    addrule(paths, path_count, target, command);

    return 0;
}

int lua_flag(lua_State *L) {
    const char *uflag = luaL_checkstring(L, 1);

    if (strcmp(uflag, flag) == 0) {
        // return a boolean to lua
        lua_pushboolean(L, 1);
    } else {
        // return a boolean to lua
        lua_pushboolean(L, 0);
    }

    return 1;
}

int main(int argc, char *argv[]) {
    printf("Bake 1.2 (self hosting since 1.0)\n");

    if (argc > 1 && strcmp(argv[1], "--help") == 0) {
        printf("Usage: %s [--help]\n", argv[0]);
        return EXIT_SUCCESS;
    } else if (argc > 1) {
        flag = argv[1];
    }

    { // scope
        struct stat st;
        if (stat("recipe.lua", &st) != 0) {
            fprintf(stderr, "Error: recipe.lua not found\n");
            return EXIT_FAILURE;
        }
    }   
    
    lua_State *L = luaL_newstate();
    luaL_openlibs(L);

    lua_register(L, "rule", lua_addrule);
    lua_register(L, "flag", lua_flag);

    if (luaL_dofile(L, "recipe.lua") != LUA_OK) {
        fprintf(stderr, "%s\n", lua_tostring(L, -1));
        lua_close(L);
        return EXIT_FAILURE;
    }

    if (nodes.count > 0)
        build_tree(&nodes.nodes[nodes.count - 1], &nodes);

    lua_close(L);

    for (int i = 0; i < nodes.count; i++) {
        for (int j = 0; j < nodes.nodes[i].requires_count; j++)
            free(nodes.nodes[i].requires[j]);

        free(nodes.nodes[i].requires);
    }

    free(nodes.nodes);

    return 0;
}
