#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include "sh_util.h"
#include "parser_sh.h"
#include "util.h"

int sh_token_word(const char* text) {
    sh_lval.str = strdup(text);
    return SH_WORD;
}

void sh_cmd_cd(char* dir) {
    char *path = dir;
    if (!path) path = getenv("HOME");
    if (path && chdir(path) != 0) {
        fprintf(stderr, "cd: %s: %s\n", path, strerror(errno));
    }
    if (dir) free(dir);
}

void sh_cmd_chroot(char* dir) {
    if (chroot(dir) != 0) {
        perror("chroot");
    }
    free(dir);
}

void sh_cmd_exec(char* cmd) {
    if (system(cmd) == -1) {
        perror("system");
    }
    free(cmd);
}

char* sh_append_arg(char* s1, char* s2) {
    size_t len = strlen(s1) + strlen(s2) + 2;
    char *res = malloc(len);
    sprintf(res, "%s %s", s1, s2);
    free(s1);
    free(s2);
    return res;
}
