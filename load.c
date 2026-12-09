#include "header.h"

void load(Hash_t *arr)
{
    FILE *fptr = fopen("database.txt", "r");
    if (fptr == NULL)
    {
        return;
    }

    int filecount;
    char str[100];
    char ch;

    while (fscanf(fptr, " # %d %99s", &filecount, str) == 2)
    {
        int index = tolower(str[0]) % 'a';
        if (index < 0 || index > 25 || filecount <= 0)
        {
            printf("Database file is corrupted\n");
            break;
        }

        Main_Node *main = malloc(sizeof(Main_Node));
        main->filecount = filecount;
        main->str = strdup(str);
        main->main_link = NULL;
        main->sub_link = NULL;

        int i = 0;
        int flag = 0;
        Sub_Node *prev_sub = NULL;
        while (i < filecount)
        {
            int count;
            char file[100];
            if (fscanf(fptr, "%d %99s", &count, file) != 2)
            {
                flag = 1;
                break;
            }

            Sub_Node *sub = malloc(sizeof(Sub_Node));
            sub->word_count = count;
            sub->file = strdup(file);
            sub->sub_link = NULL;

            if (prev_sub == NULL)
                main->sub_link = sub;
            else
                prev_sub->sub_link = sub;
            prev_sub = sub;
            i++;
        }

        if (flag == 0)
        {
            if (fscanf(fptr, " %c", &ch) != 1 || ch != '#')
            {
                flag = 1;
            }
        }

        if (flag == 1)
        {
            printf("Database file is corrupted\n");
            break;
        }

        // changed: search the bucket for the same word
        Main_Node *temp_main = arr[index].link;
        Main_Node *prev_main = NULL;
        while (temp_main != NULL && strcmp(temp_main->str, main->str) != 0)
        {
            prev_main = temp_main;
            temp_main = temp_main->main_link;
        }

        if (temp_main == NULL)                  
        {
            if (prev_main == NULL)
                arr[index].link = main;
            else
                prev_main->main_link = main;
        }
        else                                    
        {
            Sub_Node *new_sub = main->sub_link;
            while (new_sub != NULL)
            {
                Sub_Node *next_sub = new_sub->sub_link;

                Sub_Node *sub = temp_main->sub_link;
                Sub_Node *last = NULL;
                while (sub != NULL && strcmp(sub->file, new_sub->file) != 0)
                {
                    last = sub;
                    sub = sub->sub_link;
                }

                if (sub == NULL)                
                {
                    new_sub->sub_link = NULL;
                    last->sub_link = new_sub;
                    temp_main->filecount++;
                }
                else                            
                {
                    free(new_sub->file);
                    free(new_sub);
                }
                new_sub = next_sub;
            }
            free(main->str);
            free(main);
        }
    }
    fclose(fptr);
}