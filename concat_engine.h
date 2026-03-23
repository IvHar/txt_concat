#ifndef CONCAT_ENGINE_H
#define CONCAT_ENGINE_H

int is_txt_file(const char *path);
int concat_files(const char *output_path, int input_count, const char **input_paths);
void print_usage(const char *prog);

#endif
