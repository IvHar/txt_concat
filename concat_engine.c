#include "concat_engine.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int is_txt_file(const char *path) {
    const char *dot = strrchr(path, '.');
    return dot != NULL && strcmp(dot, ".txt") == 0;
}

static int copy_file(FILE *src, FILE *dst) {
    char buffer[BUFFER_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        if (fwrite(buffer, 1, bytes_read, dst) != bytes_read) {
            return 0;
        }
    }

    return ferror(src) == 0;
}

int concat_files(const char *output_path, int input_count, const char **input_paths) {
    FILE *out = fopen(output_path, "wb");
    if (!out) {
        fprintf(stderr, "Cannot create output file '%s': %s\n", output_path, strerror(errno));
        return 0;
    }

    for (int i = 0; i < input_count; i++) {
        FILE *in;

        if (!is_txt_file(input_paths[i])) {
            fprintf(stderr, "Unsupported input format: %s\n", input_paths[i]);
            fclose(out);
            remove(output_path);
            return 0;
        }

        in = fopen(input_paths[i], "rb");
        if (!in) {
            fprintf(stderr, "Cannot open input file '%s': %s\n", input_paths[i], strerror(errno));
            fclose(out);
            remove(output_path);
            return 0;
        }

        if (!copy_file(in, out)) {
            fprintf(stderr, "Read/write error while processing '%s'\n", input_paths[i]);
            fclose(in);
            fclose(out);
            remove(output_path);
            return 0;
        }

        fclose(in);
    }

    fclose(out);
    return 1;
}

void print_usage(const char *prog) {
    printf("Usage: %s <output.txt> <input1.txt> [input2.txt ...]\n", prog);
    printf("Example: %s merged.txt part1.txt part2.txt part3.txt\n", prog);
}
