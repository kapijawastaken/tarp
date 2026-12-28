#include "help.h"

#include <stdio.h>

int help() {
  char *helptext = "Usage: tarp <command>\n" 
    "Available commands:\n" 
    "install, i <package>     Installs a local or remote package\n"
    "search, s <package>      Searches all repos for a package\n"
    "filesearch, fs <package> Searches all repos for a file\n"
    "repoid, ri <repoID>      Prints the repo belonging to the RepoID\n"
    "list, l                  Lists installed packages\n"
    "count, c                 Shows the amount of installed packages\n"
    "remove, r <package>      Removes a package\n" 
    "update, u                Updates the package list\n" 
    "updategpg, ug            Updates the GPG keys\n" 
    "help, h                  Shows this page";
  puts(helptext);
  return 0;
}
