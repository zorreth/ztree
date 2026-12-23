#include <dirent.h>
#include <stdio.h>
#include <string.h>

void listdir(const char *path, size_t depth) {
  DIR *dir = opendir(path);

  if (dir == NULL) {
    perror("opendir");
    return;
  }

  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
      continue;

    for (int i = 0; i < depth; i++) {
      printf("| ");
    }

    printf("%s\n", entry->d_name);

    if (entry->d_type == DT_DIR) {
      char fullpath[1024];
      snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
      listdir(fullpath, depth + 1);
    }
  }

  closedir(dir);
}

int main(int argc, char *argv[]) {
  const char *path = argc > 1 ? argv[1] : ".";
  printf("%s\n", path);
  listdir(path, 1);
  return 0;
}
