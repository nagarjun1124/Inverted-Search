#include "header.h"
int main(int argc, char *argv[])
{
    Slist *head = NULL;
    Hash_t arr[26];
    create_hash_table(arr, 26);
    if (argc == 1)
    {
        return FAILURE;
    }
    else
    {
        int i = 1;
        while (i < argc)
        {
            if (strstr(argv[i], ".txt") == NULL)
            {
                printf("File extension should be .txt\n");
                i++;
                continue;
            }

            FILE *fptr = fopen(argv[i], "r");
            if (fptr == NULL)
            {
                printf("%s File not present in current directory\n", argv[i]);
                i++;
                continue;
            }

            int duplicate = 0;
            Slist *temp = head;

            while (temp != NULL)
            {
                if (strcmp(argv[i], temp->str) == 0)
                {
                    duplicate = 1;
                    break;
                }
                temp = temp->link;
            }

            if (duplicate)
            {
                fclose(fptr);
                i++;
                continue;
            }

            if (fgetc(fptr) == EOF)
            {
                printf("%s File is in empty\n", argv[i]);
                i++;
                continue;
            }

            Slist *new = malloc(sizeof(Slist));
            if (new == NULL)
            {
                printf("Memory not allocated dynamically\n");
                return FAILURE;
            }

            new->str = argv[i];
            new->link = NULL;
            if (head == NULL)
            {
                head = new;
            }
            else
            {
                Slist *prev = head;
                while (prev->link != NULL)
                {
                    prev = prev->link;
                }
                prev->link = new;
            }
            i++;
            fclose(fptr);
        }
    }

    if (head == NULL)
    {
        printf("Invalid files\n");
        return FAILURE;
    }
    int choice;
    
    int created = 0;
    do
    {
        printf("\n1. Create database\n");
        printf("2. Display database\n");
        printf("3. Update database\n");
        printf("4. Search database\n");
        printf("5. Save database\n");
        printf("6. Exit\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);

        switch (choice)
        {

        case 1:
            if (created == 1)
            {
                printf("Database already created\n");
            }
            else
            {
                hash_insert(&head, arr);
                created = 1;
            }
            break;

        case 2:
            list(arr);
            break;

        case 3:

            load(arr);
            break;

        case 4:

            char str[20];
            printf("Enter the word to search : ");
            scanf("%s", str);
            search(arr, str);
            break;

        case 5:
            save(arr);
            break;

        case 6:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice, enter 1 to 6\n");
        }
    } while (choice != 6);

    //hash_insert(&head, arr);
}