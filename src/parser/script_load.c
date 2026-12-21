#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "parser.h"

static int check_file(const char *path)
{
    struct stat st;

    if (stat(path, &st) != 0) {
        parser_error(path, 0, "no such file or not accessible");
        return -1;
    }
    if (!S_ISREG(st.st_mode)) {
        parser_error(path, 0, "not a regular file");
        return -1;
    }
    return 0;
}

static int read_lines(FILE *file, const char *path, script_t *script)
{
    char *line = NULL;
    size_t capacity = 0;
    size_t line_number = 0;
    const char *error = NULL;

    while (error == NULL && getline(&line, &capacity, file) != -1) {
        line_number++;
        error = parse_line(line, script);
    }
    free(line);
    if (error != NULL) {
        parser_error(path, line_number, error);
        return -1;
    }
    return 0;
}

static int load_file(const char *path, script_t *out)
{
    FILE *file;
    int status;

    if (check_file(path) != 0) {
        return -1;
    }
    file = fopen(path, "r");
    if (file == NULL) {
        parser_error(path, 0, "cannot open file");
        return -1;
    }
    status = read_lines(file, path, out);
    fclose(file);
    if (status == 0 && out->aircraft_count + out->tower_count == 0) {
        parser_error(path, 0, "script contains no entity");
        return -1;
    }
    return status;
}

int script_load(const char *path, script_t *out)
{
    my_putstr("Loading script...\n", 1);
    if (path == NULL || out == NULL) {
        return -1;
    }
    memset(out, 0, sizeof(*out));
    if (load_file(path, out) != 0) {
        script_free(out);
        return -1;
    }
    return 0;
}
