#include <dirent.h>
#include <stdio.h>

void listdir(char path[], size_t depth) {}

int main(int argc, char *argv[]) {
  const char *path = argc > 1 ? argv[1] : ".";
  printf("%s\n", path);
  return 0;
}
