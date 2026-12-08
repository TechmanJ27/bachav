#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cmds.h"
#include <stdint.h>
#include <stdbool.h>
#include "helpers.h"
#include <unistd.h>
void prt(const char* text) {
  printf("%s\n", text);
}

bool ver(int argc, char* argv[]) {
  if (argc == 1) {
    prt("v1.2.0 (indev)");
    return true;
  }
  else if (argc > 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  else 
  {
    char* arg = argv[1];
    if (arg[0] != '+') {
      printf("Error: expected a flag\n");
      return false;
    }
    else
    {
      const unsigned short G       = 3;
      const unsigned short year    = 2026;
      const unsigned short month   = 12;
      const unsigned short release = 2;
      const char*          state   = "indev";
      const char*          tag     = "feat";
      printf("%hu_%hu.%hu_r%hu-%s.%s\n",
        G,  year, month, release,
        state, tag);
      return true;
    }
  }
}
//bool wipe(int argc, char* argv[]){printf("\033[2J\033[H"); return true;}
bool _close(int argc, char* argv[]) {exit(1); return true;}
int main(void) {
  history.size = 0;
  char buffer[256];
  char* argv[64];
  bool should_close = false;
  while (!should_close) {
    int argc = 0;
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)) != NULL) printf("bcv@%s -> ", cwd);
    else printf("bcv@:< -> ");

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
    
    char * tok = strtok(buffer, " \t\n");
    while (tok != NULL && argc < 63) {
      argv[argc++] = tok;
      tok = strtok(NULL, " \t\n");
    }
    argv[argc] = NULL;
    if (argc == 0) continue;
    // command dispatcher
    typedef bool (*cmd)(int, char**);
    struct Command { const char* name; cmd func; const char* help; };

    static const struct Command commands[] = 
    {
      {"version",  ver,      "Displays current Bachav version"},
      {"ndir",     ndir,     "Creates a new directory"},
      {"sdir",     sdir,     "Creates a new directory and makes it your new working directory"},
      {"del",      del,      "Deletes a file"},
      {"makef",    makef,    "Makes a new file"},
      {"goto",     goto_,    "Changes your current working directory"},
      {"showdir",  showdir,  "Prints current working directory"},
      {"peek",     peek,     "Lists directory contents"},
      //{"wipe",     wipe,     "Wipes the terminal"},
      {"cmdlst",   cmdlst,   "Prints a list of all current commands"},
      {"close",    _close,    "Closes the terminal"},
      {"shortcut", shortcut, "Creates a shortcut for a directory"}
    };
    bool success = false;
    for (size_t i = 0; i < sizeof(commands)/sizeof(commands[0]); i++) 
    {
      //if (strcmp(argv[0], "close") == 0) break;
      if (strcmp(argv[0], commands[i].name) == 0) 
      {
        commands[i].func(argc,argv);
        success = true;
        if (history.size >= historyMax) {
          shift(commands[i]);
        } else {
          history.histArr[history.size] = commands[i];
          history.size = history.size + 1;
        }
      }
      else if (strcmp(argv[0], commands[i].name) == 0 && argv[1][0] == '?')
      {
        printf("%s: %s\n", commands[i].name, commands[i].help);
      } 

    }
    if (!success) printf("Sorry, %s is not a command we recognize.\n", argv[0]);
  }
  return 0;
}
