#ifndef CMDS_H
#define CMDS_H

#include <stdbool.h>
#include <stddef.h>

typedef bool (*cmd_executor)(int argc, char* argv[]);

struct builtin_command {
  const char* name;
  cmd_executor func;
  const char* help;
};

bool cmd_makef(int argc, char* argv[]);
bool cmd_showdir(int argc, char* argv[]);
bool cmd_ndir(int argc, char* argv[]);
bool cmd_del(int argc, char*argv[]);
bool cmd_peek(int argc, char* argv[]);
bool cmd_goto_(int argc, char* argv[]);
bool cmd_sdir(int argc, char* argv[]);
bool cmd_cmdlst(int argc, char* argv[]);
bool cmd_shortcut(int argc, char* argv[]);
bool cmd_close(int argc, char* argv[]);
bool cmd_ver(int argc, char* argv[]);
// bool cmd_wipe(int argc, char* argv[]);

static const struct builtin_command builtin_commands[] = {
  {"version",  cmd_ver,      "Displays current Bachav version"},
  {"ndir",     cmd_ndir,     "Creates a new directory"},
  {"sdir",     cmd_sdir,     "Creates a new directory and makes it your new working directory"},
  {"del",      cmd_del,      "Deletes a file"},
  {"makef",    cmd_makef,    "Makes a new file"},
  {"goto",     cmd_goto_,    "Changes your current working directory"},
  {"showdir",  cmd_showdir,  "Prints current working directory"},
  {"peek",     cmd_peek,     "Lists directory contents"},
  //{"wipe",     cmd_wipe,     "Wipes the terminal"},
  {"cmdlst",   cmd_cmdlst,   "Prints a list of all current commands"},
  {"close",    cmd_close,    "Closes the terminal"},
  {"shortcut", cmd_shortcut, "Creates a shortcut for a directory"}
};

static constexpr size_t builtin_commands_length = sizeof builtin_commands / sizeof *builtin_commands;

#endif

