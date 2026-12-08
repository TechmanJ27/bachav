#ifndef HELPERS_H
#define HELPERS_H
bool HASFLAG(int argc, char* argv[], char* flag);
bool HASFLAGS(int argc, char* argv[]);
short HOWMANYFLAGS(int argc, char* argv[]);
bool deletedir(const char* pathname);
bool WSHORT(const char* name, const char* dir);
extern int headIndex;
#endif
