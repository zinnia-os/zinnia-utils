// SPDX-License-Identifier: BSD-3-Clause

#include <stdio.h>
#include <string.h>
#include <sys/mount.h>

static void usage(const char* argv0) {
    fprintf(stderr, "usage: %s [-r] <fstype> <target> [source]\n", argv0);
    fprintf(stderr, "       %s --move <source> <target>\n", argv0);
}

int main(int argc, char** argv) {
    if (argc >= 2 && (!strcmp(argv[1], "--move") || !strcmp(argv[1], "-m"))) {
        if (argc != 4) {
            usage(argv[0]);
            return 2;
        }

        int error = mount("none", argv[3], MNT_MOVE, argv[2]);
        if (error) {
            fprintf(stderr, "mount: %s\n", strerror(error));
            return 1;
        }

        return 0;
    }

    int flags = 0;
    int arg = 1;
    if (arg < argc && !strcmp(argv[arg], "-r")) {
        flags |= MNT_RDONLY;
        arg++;
    }

    if (argc - arg < 2) {
        usage(argv[0]);
        return 2;
    }

    const char* fstype = argv[arg];
    const char* target = argv[arg + 1];
    const char* source = argc - arg >= 3 ? argv[arg + 2] : NULL;

    int error = mount(fstype, target, flags, (void*)source);
    if (error) {
        fprintf(stderr, "mount: %s\n", strerror(error));
        return 1;
    }

    return 0;
}
