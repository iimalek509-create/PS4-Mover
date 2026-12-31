#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>

#define SRC_ROOT "/app0/user"   // أو عدّله إلى "/data/tmp_user" / "/mnt/usb0/user"
#define DST_ROOT "/user"

static int copy_verify_file(const char* src, const char* dst) {
    FILE* in = fopen(src, "rb");
    if (!in) return -1;
    FILE* out = fopen(dst, "wb");
    if (!out) { fclose(in); return -1; }

    const size_t cap = 1024 * 1024;
    unsigned char* buf = (unsigned char*)malloc(cap);
    if (!buf) { fclose(in); fclose(out); return -1; }

    size_t n, r_sum = 0, w_sum = 0;
    while ((n = fread(buf, 1, cap, in)) > 0) {
        r_sum += n;
        size_t w = fwrite(buf, 1, n, out);
        w_sum += w;
        if (w != n) { free(buf); fclose(in); fclose(out); return -1; }
    }
    free(buf);
    fclose(in);
    fclose(out);
    return (r_sum == w_sum) ? 0 : -1;
}

static int move_file(const char* src, const char* dst) {
    if (rename(src, dst) == 0) return 0;
    if (copy_verify_file(src, dst) == 0 && unlink(src) == 0) return 0;
    return -1;
}

static int move_tree(const char* src, const char* dst) {
    struct stat st;
    if (stat(src, &st) != 0) return -1;

    if (!S_ISDIR(st.st_mode)) {
        return move_file(src, dst);
    }

    mkdir(dst, 0777);
    DIR* d = opendir(src);
    if (!d) return -1;

    struct dirent* e;
    char sp[512], dp[512];
    int ok = 0;

    while ((e = readdir(d)) != NULL) {
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        snprintf(sp, sizeof(sp), "%s/%s", src, e->d_name);
        snprintf(dp, sizeof(dp), "%s/%s", dst, e->d_name);
        if (move_tree(sp, dp) != 0) ok = -1;
    }
    closedir(d);

    if (ok == 0) rmdir(src); // يحذف المجلد المصدر فقط إذا فرغ بالكامل
    return ok;
}

int main(void) {
    mkdir(DST_ROOT, 0777);
    return move_tree(SRC_ROOT, DST_ROOT);
}
