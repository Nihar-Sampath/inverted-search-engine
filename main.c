#include "operations.h"

int main(int argc, char *argv[])
{
    flist *head = NULL;

    /* 1. Validate command-line arguments and build the file list */
    if (validate(argc, argv, &head) == FAILURE)
    {
        free_flist(&head);
        return 0;
    }

    /* 2. Initialise the 27-bucket hash table */
    hash_t hash[TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        hash[i].index = i;
        hash[i].link = NULL;
    }

    int created = 0;   /* create_database already done?  */
    int updated = 0;   /* update_database already done?  */
    int choice;

    /* 3. Menu loop */
    while (1)
    {
        printf("\n==== INVERTED SEARCH ====\n");
        printf("1. Create database\n");
        printf("2. Display database\n");
        printf("3. Search database\n");
        printf("4. Save database\n");
        printf("5. Update database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            if (ch == EOF)
                break;
            printf("ERROR: Please enter a number between 1 and 6.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                if (created)
                    printf("INFO: Database has already been created.\n");
                else if (create_database(head, hash) == SUCCESS)
                    created = 1;
                break;

            case 2:
                display_database(hash);
                break;

            case 3:
                search_database(hash);
                break;

            case 4:
                save_database(hash);
                break;

            case 5:
                if (created || updated)
                    printf("ERROR: Update is only allowed before the database is created or updated.\n");
                else if (update_database(hash, &head) == SUCCESS)
                    updated = 1;
                break;

            case 6:
                free_database(hash);
                free_flist(&head);
                printf("Exiting. Goodbye!\n");
                return 0;

            default:
                printf("ERROR: Invalid choice. Enter 1-6.\n");
        }
    }

    free_database(hash);
    free_flist(&head);
    return 0;
}
