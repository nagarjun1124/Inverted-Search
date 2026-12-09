#include "header.h"
void search(Hash_t *arr, char *str)
{
            int index = tolower(str[0]) % 'a';
    int flag = 0;
    if (arr[index].link != NULL)
    {
        Main_Node *main = arr[index].link;
        while (main != NULL)
        {
            if (strcmp(main->str, str) == 0)
            {
                flag = 1;
                Sub_Node *sub = main->sub_link;
                printf("'%s' present in these files\n", str);
                while (sub != NULL)
                {
                    printf("%d %s\n", sub->word_count, sub->file);
                    sub = sub->sub_link;
                }
                break;
            }
            else
            {
                main = main->main_link;
            }
        }
    }
    if (flag == 0)
    {
        printf("'%s' is not present in hashtable\n", str);
    }
}