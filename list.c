#include "header.h"

void list(Hash_t *arr)
{
    int i = 0;
    while (i < 26)
    {
        if (arr[i].link != NULL)
        {
            Main_Node *temp = arr[i].link;
            while(temp != NULL)
            {
                printf("WORD : %s\n ",temp->str);
                Sub_Node *sub = temp->sub_link;
                while(sub != NULL)
                {
                    printf("\t'%d' times in '%s' file\n",sub->word_count,sub->file);
                    sub = sub->sub_link;
                }
                temp = temp->main_link;
            }
        }
        i++;
    }
}