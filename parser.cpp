#include "Tree/tree.hpp"
#include <stdio.h>
#include <assert.h>

static int get_G(const char *s);
static int get_E(const char *s, const char **p);
static int get_T(const char *s, const char **p);
static int get_P(const char *s, const char **p);
static int get_N(const char *s, const char **p);

static void syntax_error(const char *s, const char **p);


int main(int argc, char *argv[]) {
    if (argc != 2) return 1;
    const char *str = argv[1];
    printf("%d\n", get_G(str));

    return 0;
}


int get_G(const char *s) {
    assert(s != NULL);

    const char *p = s;

    int val = get_E(s, &p);

    if (*p != '$') syntax_error(s, &p);

    return val;
}


int get_E(const char *s, const char **p) {
    assert(s != NULL);
    assert(p != NULL);

    int val = get_T(s, p);

    while (**p == '+' || **p == '-') { // TODO: to is_op_with_priority_N()
        int op = **p;
        ++(*p);
        int inner_val = get_T(s, p);
        if (op == '+')  val += inner_val;
        if (op == '-')  val -= inner_val;
    }

    return val;
}


int get_T(const char *s, const char **p) {
    assert(s != NULL);
    assert(p != NULL);

    int val = get_P(s, p);

    while (**p == '*' || **p == '/') { // TODO: to is_op_with_priority_N()
        int op = **p;
        ++(*p);
        int inner_val = get_P(s, p);
        if (op == '*')  val *= inner_val;
        if (op == '/')  val /= inner_val;
    }

    return val;
}


int get_P(const char *s, const char **p) {
    assert(s != NULL);
    assert(p != NULL);

    if (**p == '(') {
        ++(*p);
        int val = get_E(s, p);
        if (**p != ')') syntax_error(s, p);
        ++(*p);
        return val;
    }
    else
        return get_N(s, p);
}


int get_N(const char *s, const char **p) {
    assert(s != NULL);
    assert(p != NULL);

    int val = 0;

    while ('0' <= **p && **p <= '9') {
        val = val * 10 + **p - '0'; // TODO: to func
        ++(*p);
    }

    return val;
}


void syntax_error(const char *s, const char **p) {
    assert(s != NULL);
    assert(p != NULL);

    fprintf(stderr, "Syntax error in expression [%s]:\n\'%c\' at %ld position\n", s, **p, *p - s);
}
