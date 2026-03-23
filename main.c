#include "concat_engine.h"
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }

    if (!is_txt_file(argv[1])) {
        fprintf(stderr, "Output file must have .txt extension\n");
        return 1;
    }

    if (!concat_files(argv[1], argc - 2, (const char **)(argv + 2))) {
        return 1;
    }

    printf("Concatenation completed successfully: %s\n", argv[1]);
    return 0;
}
