#ifndef FILES_H_
#define FILES_H_

#define INITIAL_CAPACITY 6


typedef struct {
    char **files;
    size_t size;
    size_t capacity;
} FileList;

typedef struct {
    char **lines;
    size_t size;
    size_t capacity;
} FileLines;

FileList GetFiles(const char *Directory, const char *FileType);
void AddFile(FileList *List, const char *FileName);
void AddLine(FileLines *Lines, const char *Line);
FileLines ReadLines(const char *FileName);
FileList CombineFilesLists(FileList *FList, FileList *SList);

#endif // FILES_H_