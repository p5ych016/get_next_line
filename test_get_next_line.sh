#!/usr/bin/env bash
# Usage: bash test_get_next_line.sh [project_folder]
# Tests mandatory files, and the bonus files if they exist

DIR="${1:-.}"
TMP=$(mktemp -d) || exit 1
trap 'rm -rf "$TMP"' EXIT
TOTAL=0

cat > "$TMP/main.c" << 'C'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

char *get_next_line(int fd);

static int pass, fail;

static int make_fd(const char *s)
{
    FILE *f = tmpfile();
    fputs(s, f);
    fflush(f);
    lseek(fileno(f), 0, SEEK_SET);
    return fileno(f);
}

/* reads one line and compares it with the start of *s */
static void one(int fd, const char **s)
{
    const char *nl = strchr(*s, '\n');
    size_t n = nl ? (size_t)(nl - *s) + 1 : strlen(*s);
    char *line = get_next_line(fd);

    if (n == 0 ? line != NULL : (!line || strlen(line) != n || memcmp(line, *s, n)))
        exit(1);
    free(line);
    *s += n;
}

static void file_case(const char *s)
{
    int fd = make_fd(s);
    while (*s)
        one(fd, &s);
    one(fd, &s);
    one(fd, &s);
}

static void stdin_case(const char *s)
{
    dup2(make_fd(s), 0);
    while (*s)
        one(0, &s);
    one(0, &s);
}

static void bad_fd(const char *s)
{
    int fd = make_fd(s);
    close(fd);
    if (get_next_line(-1) || get_next_line(fd))
        exit(1);
}

#ifdef BONUS
static void multi_fd(const char *s)
{
    const char *a = s, *b = "1\n2\n3\n", *c = "x\n\ny";
    int fa = make_fd(a), fb = make_fd(b), fc = make_fd(c), i;

    for (i = 0; i < 6; i++)
    {
        one(fa, &a);
        one(fb, &b);
        one(fc, &c);
    }
}
#endif

static void run(const char *name, void (*f)(const char *), const char *s)
{
    int st;
    pid_t p;

    fflush(stdout);
    p = fork();
    if (p == 0)
    {
        alarm(10);
        f(s);
        exit(0);
    }
    waitpid(p, &st, 0);
    if (WIFEXITED(st) && WEXITSTATUS(st) == 0)
        pass++;
    else
    {
        fail++;
        printf("  KO %s%s\n", name, WIFSIGNALED(st) ? " (crash/timeout)" : "");
    }
}

int main(void)
{
    static char big[5003];

    memset(big, 'a', 5000);
    strcpy(big + 5000, "\nb");
    run("empty file", file_case, "");
    run("only newline", file_case, "\n");
    run("many empty lines", file_case, "\n\n\n\n");
    run("one char, no newline", file_case, "a");
    run("one line", file_case, "hello\n");
    run("no final newline", file_case, "one\ntwo\nthree");
    run("mixed lines", file_case, "a\n\nbb\n\n\nccc\n");
    run("41 chars", file_case, "12345678901234567890123456789012345678901\n");
    run("42 chars", file_case, "123456789012345678901234567890123456789012\n");
    run("long line (5000)", file_case, big);
    run("stdin", stdin_case, "from\nstdin\n");
    run("invalid fd", bad_fd, "x\n");
#ifdef BONUS
    run("multiple fds", multi_fd, "aaa\nbbb\nccc\n");
#endif
    printf("  Passed: %d  Failed: %d\n", pass, fail);
    return fail != 0;
}
C

# use the sanitizer (memory errors and leaks) when the compiler has it
SAN="-g -fsanitize=address"
echo 'int main(void){return 0;}' > "$TMP/c.c"
cc $SAN "$TMP/c.c" -o "$TMP/c" 2>/dev/null && "$TMP/c" 2>/dev/null || SAN="-g"

# $1 = suffix ("" or _bonus), $2 = extra flag
suite() {
    local size flag
    for size in default 1 2 41 42 43 1000 10000000; do
        flag="-D BUFFER_SIZE=$size"
        [ "$size" = default ] && flag=""
        echo "== BUFFER_SIZE $size $1 =="
        if ! cc -Wall -Wextra -Werror $SAN $flag $2 -I "$DIR" "$TMP/main.c" \
            "$DIR/get_next_line$1.c" "$DIR/get_next_line_utils$1.c" -o "$TMP/test"; then
            echo "  KO compilation"; TOTAL=1; continue
        fi
        "$TMP/test" 2>"$TMP/err" || { TOTAL=1; grep -m3 'ERROR\|SUMMARY' "$TMP/err"; }
    done
}

[ -f "$DIR/get_next_line.c" ] || [ -f "$DIR/get_next_line_bonus.c" ] \
    || { echo "get_next_line files not found in $DIR"; exit 1; }
[ -f "$DIR/get_next_line.c" ] && suite "" ""
[ -f "$DIR/get_next_line_bonus.c" ] && suite _bonus -DBONUS
exit $TOTAL
