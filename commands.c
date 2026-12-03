#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include <dirent.h>
#include <stdbool.h>
#include <ftw.h>
struct stat sb;
// helpers
bool HASFLAG(int argc, char* argv[], char* flag) {
  for (int i = 0; i < argc; i++) {
    if (strcmp(flag, argv[i]) == 0) return true;
  } return false;
}

bool makef(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  FILE*file = fopen(argv[1], "w");
  if (file == NULL) {
    printf("Unknown error creating file\n");
    return false;
  } else {
    fclose(file);
    printf("Successfully created '%s'\n", argv[1]);
    return true;
  }
  return false;
}

bool showdir(int argc, char* argv[]) {
  char cwd[512];
  if (getcwd(cwd, sizeof(cwd)) != NULL) {
    printf("Current directory: %s\n", cwd);
    return true;
  } else {
    printf("Error: Could not retrieve current working directory\n");
    return false;
  }
}

bool ndir(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  int result = mkdir(argv[1], 0755);
  if (result != 0) { printf("Error: Could not create specified directory\n"); return false ;} 
  else { printf("Sucessfully created directory '%s'\n", argv[1]); return true;  }
}

bool del(int argc, char* argv[]) {
  if (argc != 2 && !HASFLAG(argc,argv,"+dir")) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  char* flag = NULL;
  char* toDEL = NULL;
  if (HASFLAG(argc,argv,"+dir")) {
    flag = "+dir";
  }
  if (!HASFLAG(argc,argv,"+dir") && argc == 3) {
    toDEL = argv[1];
  }
  if (flag == NULL) {
    if(remove(toDEL) != 0 ) {
      printf("Error: could not delete specified file:\n");
      perror(NULL);
      return false;
    } else {
      printf("Successfully deleted '%s'\n");
      return true;
    }
  }
  else {
    int nempty;
    if (HASFLAG(argc,argv,"+dir")) nempty = rmdir(argv[2]);
    if (nempty == -1) 
    {
      struct dirent *entry;
      deletedir(argv[2]);
    }
  }
}

bool deletedir(char* pathname) {
  DIR*dir = opendir(pathname);
  while ((entry = readdir(dir)) != NULL) 
  {
    if (stat(pathname, &sb) == 0) {
      if (S_ISDIR(sb.st_mode)) 
      {
        deletedir(pathname);
      } 
      else 
      {
        const char* name = entry->d_name;
        if(remove(name) != 0 ) 
        {
          printf("Error: could not delete file in dir:\n");
          perror(NULL);
        }
        return true;
      }
    }
    else 
    {
      printf("Error: Directory '%s' does not exist, so it cannot be deleted\n");
      return false;
    }
  }
}

bool peek(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  bool flag = HASFLAG(argc,argv,"+long");
  DIR *dir = HASFLAG(argc,argv,"+long") ? opendir(argv[2]) : opendir(argv[1]);
  if (!dir) {
    printf("Error: could not peek inside '%s'\n", argv[1]);
    return false;
  }
   if (flag) printf("Showing contents of '%s'\n", argv[2]);
   else printf("Showing contents of '%s'\n", argv[1]);
  struct dirent *entry;
  int i = 0;
  if (flag) {
    while ((entry = readdir(dir)) != NULL) {
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
      printf("%s\n", entry->d_name);
    } 
    return true;
  } else {
    while ((entry = readdir(dir)) != NULL) {
      if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
      printf(" %s", entry->d_name);
      i++;
      if (i % 6 != 0) {
        printf("  ");
      }
      else printf("\n");
    }
    printf("\n");
    closedir(dir);
    return true;
  }
  closedir(dir);
}
bool goto_(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  if (chdir(argv[1]) != 0) {
    printf("Error: could not go to directory %s", argv[1]);
    return false;
  }
  return true;
}

bool sdir(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Error: Expected 1 argument, got %d\n", argc - 1);
    return false;
  }
  if (!ndir(argc, argv)) {
    printf("Something went wrong while making the new directory.\n");
    return false;
  }
  if (!goto_(argc, argv)) {
    printf("Something went wrong while trying to access the new directory.\n");
    return false;
  }
  return true;
}

bool cmdlst(int argc, char* argv[]) {
  char* cmds[8] = {
    "version", 
    "makef", 
    "showdir",
    "ndir",
    "del",
    "peek",
    "goto",
    "sdir"
  };
  char* help[8] = { 
    "Displays current shell version", 
    "Creates a file",
    "Prints current working directory",
    "Creates a new directory",
    "Deletes a file/directory (CURRENTLY NOT WORKING!!)",
    "Lists directory contents",
    "Changes current working directory",
    "Creates a new directory and changes into it"
  };
  if (argc == 1) {
    for (int i = 0; i < 8; i++) {
      printf("%s: %s\n", cmds[i], help[i]);
    }
  } 
  return true;
}
