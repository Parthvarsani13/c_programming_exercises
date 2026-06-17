#include "header.h"

typedef struct str
{
    const char *data;
    size_t str_size;
} string_view;

string_view sv(const char *str)
{
    return (string_view){
        // new method of returning struct with data modification
        .data = str,
        .str_size = strlen(str),
    };
}

void chop_right(string_view *st, size_t n)
{
    if (n > st->str_size)
        n = st->str_size;

    st->str_size -= n;
}

void chop_left(string_view *st, size_t n)
{
    if (st->str_size == 0)
        return;

    st->data += n;
    st->str_size -= n;
}

int main()
{
    char *s = "parth_varsani";

    // we cant chop or make changes on str literals, its in .rodata
    // hence we should copy it to either stack or heap and do ops

    char *st = strdup("parth_varsani");
    // now strdup will copy string literal to heap and return first pointer address value to st
    // so,
    int n = strlen(st);

    st[n - 1] = 0; // this is now possible
}