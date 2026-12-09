#include "header.h"

void hash_insert(Slist **head, Hash_t *arr)
{
    Slist *temp = *head;
    while (temp != NULL)
    {
        FILE *fptr = fopen(temp->str, "r");
        char str[100];
        rewind(fptr);
        while (fscanf(fptr, "%s", str) != EOF)
        {
            int index = tolower(str[0]) % 'a';
            if (arr[index].link == NULL)
            {
                Main_Node *main = malloc(sizeof(Main_Node));
                main->filecount = 1;
                main->str = strdup(str);
                main->main_link = NULL;
                Sub_Node *sub = malloc(sizeof(Sub_Node));
                sub->word_count = 1;
                sub->file = temp->str;
                sub->sub_link = NULL;
                main->sub_link = sub;
                arr[index].link = main;
            }
            else
            {
                int flag = 0;
                Main_Node *temp_main = arr[index].link;
                Main_Node *prev_main = NULL; 
                while (temp_main != NULL)    
                {
                    if (strcmp(temp_main->str, str) == 0)
                    {
                        Sub_Node *sub = temp_main->sub_link;
                        Sub_Node *prev_sub = NULL; 
                        while (sub != NULL)        
                        {
                            if (strcmp(temp->str, sub->file) == 0)
                            {
                                sub->word_count++;
                                flag = 1;
                                break;
                            }
                            prev_sub = sub; 
                            sub = sub->sub_link;
                        }

                        if (sub == NULL)
                        {
                            Sub_Node *new = malloc(sizeof(Sub_Node));
                            new->file = temp->str;
                            new->word_count = 1;
                            new->sub_link = NULL;
                            prev_sub->sub_link = new; 
                            temp_main->filecount++;   
                            flag = 1;
                        }
                        break; 
                    }
                    prev_main = temp_main; 
                    temp_main = temp_main->main_link;
                }

                if (flag == 0)
                {
                    Main_Node *main = malloc(sizeof(Main_Node));
                    main->filecount = 1;
                    main->str = strdup(str);
                    main->main_link = NULL;
                    Sub_Node *sub = malloc(sizeof(Sub_Node));
                    sub->word_count = 1;
                    sub->file = temp->str;
                    sub->sub_link = NULL;
                    main->sub_link = sub;
                    prev_main->main_link = main; 
                }
            }
        }
        fclose(fptr);
        temp = temp->link;
    }
}
