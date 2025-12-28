#include <dirent.h> 
#include <stdio.h> 
#include <string.h>
#include <stdlib.h>

#include "files.h"

void AddFile(FileList *List, const char *FileName) {
    if (List->size == List->capacity) {
        List->capacity *= 2;
        List->files = realloc(List->files, List->capacity * sizeof(char *));
        if (!List->files) {
            perror("files.c AddFile: Failed to realloc memory");
            exit(EXIT_FAILURE);
        }
    }
    List->files[List->size] = strdup(FileName);
    List->size++;
}

FileList CombineFilesLists(FileList *FList, FileList *SList) {
    int capacities = FList->capacity + SList->capacity;
    FileList updatedList = {
        .size = FList->size + SList->size,
        .capacity = capacities,
        .files = malloc(capacities * sizeof(char*))
    };
    memcpy(updatedList.files, FList->files, FList->size * sizeof(char(*)));
    memcpy(updatedList.files + FList->size, SList->files, SList->size * sizeof(char(*)));
    
    return updatedList;
}

FileList GetFiles(const char *Directory, const char *FileType) {
    DIR *d;
    struct dirent *dir;
    char *dot;
    d = opendir(Directory);
    FileList files = {
        .size = 0,
        .capacity = INITIAL_CAPACITY,
        .files = malloc(INITIAL_CAPACITY * sizeof(char *))
    };
    if (d) {
        size_t FileTypenLen = strlen(FileType);
        char filename[1024] = "";
        while ((dir = readdir(d)) != NULL) {
            if (FileTypenLen >= strlen(dir->d_name))
                continue;
            dot = strrchr(dir->d_name, '.');
            if (!dot || strcmp(dot, FileType))
                continue;
            strcpy(filename, Directory);            
            strcat(filename, dir->d_name);
            AddFile(&files, filename);
        }
        closedir(d);
    }

    return files;
}

void AddLine(FileLines *Lines, const char *Line) {
    if (Lines->size == Lines->capacity) {
        Lines->capacity *= 2;
        Lines->lines = realloc(Lines->lines, Lines->capacity * sizeof(char *));
        if (!Lines->lines) {
            perror("files.c AddLine: Failed to realloc memory");
            exit(EXIT_FAILURE);
        }
    }
    Lines->lines[Lines->size] = strdup(Line);
    Lines->size++;
}

FileLines ReadLines(const char *FileName) {
    FILE * fp;
    char * line = NULL;
    size_t len = 0;
    int read;
    FileLines fileLines = {
        .size = 0,
        .capacity = INITIAL_CAPACITY,
        .lines = malloc(INITIAL_CAPACITY * sizeof(char *))
    };

    fp = fopen(FileName, "r");
    if (fp == NULL)
        exit(EXIT_FAILURE);

    while ((read = getline(&line, &len, fp)) != -1) {
        if (read == 1 || line[0] == ';') continue;
        if (line[read-1] == '\n') line[read-1] = '\0';
        AddLine(&fileLines, line);
    }
    fclose(fp);
    return fileLines;
}
