#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "hash_table.h"
#include "files.h"

const char *keywords[] = {
    "Volume", "Theme", "MusicIndex",
};
#define keywords_count (sizeof(keywords)/sizeof(keywords[0]))

bool is_keyword_valid(char *keyword) {
    return false;
}

hash_table* GetConfig(void) {
    hash_table* config = ht_create();

    FileLines fileLines = ReadLines("static/.env");

    char *token; 
    char *Key;
    char *Value;
    for (size_t i = 0; i < fileLines.size; i++)
    {
        token = strtok(fileLines.lines[i], "=");
        Key = token;
        token = strtok(NULL, "="); 
        Value = token;

        if (Value == NULL) {
            Value = "";
        }

        ht_set(config, Key, Value);

        // printf("%s=%s - %s\n", Key, Value, fileLines.lines[i]);
    }

    return config;
}

void SetConfig(hash_table *config) {
    // FileLines fileLines = ReadLines("static/.env");

    // char *token; 
    // char *Key;
    // char *Value;
    // for (size_t i = 0; i < fileLines.size; i++)
    // {
    //     token = strtok(fileLines.lines[i], "=");
    //     Key = token;
    //     token = strtok(NULL, "="); 
    //     Value = token;

    //     if (Value == NULL) {
    //         Value = "";
    //     }

    //     ht_set(config, Key, Value);

    //     // printf("%s=%s - %s\n", Key, Value, fileLines.lines[i]);
    // }

    // return config;

}