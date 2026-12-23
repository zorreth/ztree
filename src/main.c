#include <dirent.h>
#include <stdio.h>

int invalid_dirname(char *dirname) {
  // Invalidate "." and ".."
  return dirname[0] == '.' &&
         (dirname[1] == '\0' || (dirname[1] == '.' && dirname[2] == '\0'));
}

int count_files(const char *path) {
  DIR *dir = opendir(path);
  int n = 0;

  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (invalid_dirname(entry->d_name) == 0)
      n++;
  }

  return n;
}

void listdir(const char *path, size_t depth) {
  DIR *dir = opendir(path);

  if (dir == NULL) {
    perror("opendir");
    return;
  }

  int files_count = count_files(path);
  int current_file = 1;

  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    if (invalid_dirname(entry->d_name))
      continue;

    for (int i = 0; i < depth; i++) {
      if (i == depth - 1 && current_file == files_count) {
        printf("└ ");
      } else {
        printf("│ ");
      }
    }

    printf("%s\n", entry->d_name);

    if (entry->d_type == DT_DIR) {
      char fullpath[1024];
      snprintf(fullpath, sizeof(fullpath), "%s/%s", path, entry->d_name);
      listdir(fullpath, depth + 1);
    }

    current_file++;
  }

  closedir(dir);
}

int main(int argc, char *argv[]) {
  const char *path = argc > 1 ? argv[1] : ".";
  printf("%s\n", path);
  listdir(path, 1);
  return 0;
}
