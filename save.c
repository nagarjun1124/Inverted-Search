#include "header.h"

void save(Hash_t *arr)
{
    int i = 0;
    FILE *fptr = fopen("database.txt","w");
    if(fptr == NULL)
    {
        return ;
    }
    while (i < 26)
    {
        if (arr[i].link != NULL)
        {
            Main_Node *temp = arr[i].link;
            while(temp != NULL)
            {
                fprintf(fptr,"# %d %s\n",temp->filecount,temp->str);
                Sub_Node *sub = temp->sub_link;
                while(sub != NULL)
                {
                    fprintf(fptr,"%d %s",sub->word_count,sub->file);
                    if(sub->sub_link != NULL)
                    {
                        fprintf(fptr,"\n");
                    }
                    sub = sub->sub_link;
                }
                fprintf(fptr," #\n");
                temp = temp->main_link;
            }
        }
        i++;
    }
    fclose(fptr);
}