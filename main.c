#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>
#include <limits.h>
#include "commands.h"

static constexpr char fmt1_prompt_cwd[] = "bcv@%s -> ";
static constexpr char msg_prompt_no_cwd[] = "bcv@:< -> ";

static constexpr char fmt1_unrecognized_command[] = "Sorry, %s is not a command we recognize.\n";
static constexpr char fmt2_help_output[] = "%s: %s\n";

static constexpr char arg_delim[] = " \t\n";
static constexpr char help_char = '?';

static constexpr size_t input_buffer_size = 256;
static constexpr size_t max_arguments = 64;

void run_alias() {
  char commands[] = aliases[cmd_index - builtin_commands_length];
  strtok(commands, " && ");
  for (int i = 0; i < sizeof commands; i++) {
    char buffer[] = commands[i];
    
    char* tok = strtok(buffer, arg_delim);
    while (tok != nullptr && argc < max_arguments - 1) {
      argv[argc++] = tok;
      tok = strtok(nullptr, arg_delim);
    }

    argv[argc] = NULL;
    if (argc == 0)
      continue;

      // command dispatcher
    size_t cmd_index = 0;
    for (; cmd_index < builtin_commands_length; cmd_index++)
      if (strcmp(argv[0], builtin_commands[cmd_index].name) == 0)
        break;
  
    if (cmd_index >= builtin_commands_length) {
      if (has(cmd_index, *aliases, alias_size)) {
        printf("Cannot nest aliases");
        break;
      } else {
        printf(fmt1_unrecognized_command, argv[0]);
        continue;
      }
    }
    
    auto cmd = builtin_commands[cmd_index];
  
    if (argc > 1 && argv[1][0] == help_char)
      printf(fmt2_help_output, cmd.name, cmd.help);
    else
      cmd.func(argc, argv);
  }
}

int main(void) {
  char buffer[input_buffer_size];
  char* argv[max_arguments];

  while (true) {
    int argc = 0;
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof cwd) != nullptr)
      printf(fmt1_prompt_cwd, cwd);
    else
      printf(msg_prompt_no_cwd);

    if (fgets(buffer, sizeof buffer, stdin) == nullptr)
      break;
    
    char* tok = strtok(buffer, arg_delim);
    while (tok != nullptr && argc < max_arguments - 1) {
      argv[argc++] = tok;
      tok = strtok(nullptr, arg_delim);
    }

    argv[argc] = NULL;
    if (argc == 0)
      continue;

    // command dispatcher
    size_t cmd_index = 0;
    for (; cmd_index < builtin_commands_length; cmd_index++)
      if (strcmp(argv[0], builtin_commands[cmd_index].name) == 0)
        break;

    if (cmd_index >= builtin_commands_length) {
      if (has(cmd_index - builtin_commands_length, *aliases, alias_size)) {
        run_alias();
      } else {
        printf(fmt1_unrecognized_command, argv[0]);
        continue;
      }
    }
    
    auto cmd = builtin_commands[cmd_index];

    if (argc > 1 && argv[1][0] == help_char)
      printf(fmt2_help_output, cmd.name, cmd.help);
    else
      cmd.func(argc, argv);
  }

  return 0;
}
