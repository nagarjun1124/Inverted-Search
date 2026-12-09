#include "header.h"

void create_hash_table(Hash_t *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
}