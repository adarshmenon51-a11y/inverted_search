/*
	Name: Adarsh Menon
	Batch: 26018F
	Description: Inverted Search
	
*/

#include "inverted.h"
#include<stdlib.h>
#include<stdio.h>
#include<string.h>

int main(int argc, char *argv[])
{
    Slist *head = NULL;
    hash_t hash_table[28];

    int choice;
    char word[30];
    char filename[30];

    int update_done = 0;
    int create_done = 0;
    int db_ready = 0;

    // Initialize hash table
    for(int i = 0; i < 28; i++)
    {
        hash_table[i].index = i;
        hash_table[i].link = NULL;
    }

    // Store command line filenames
    if(argc >= 2)
    {
        if(cli_to_list(&head, argv + 1) == FAILURE)
        {
            printf("No valid input files available.\n");
        }
    }
    else
    {
        printf("No input files provided.\n");
    }


    // Display menu
    while(1)
    {
        printf("\n========== INVERTED SEARCH ==========\n\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        
        if(scanf("%d", &choice) != 1)
		{
			printf("Invalid input!\n");

			// Clear remaining input buffer
			while(getchar() != '\n');

			continue;
		}

        switch(choice)
        {
            case 1:
			{
				if(create_done)
				{
					printf("Database already created.\n");
					break;
				}

				if(create_db(head, hash_table) == SUCCESS)
				{
					create_done = 1;
					db_ready = 1;
					printf("Database created successfully!\n");
				}

				break;
			}

            case 2:
            {
				if(!db_ready)
				{
					printf("Database is not available. Create or update it first.\n");
					break;
				}
                display_db(hash_table);
                break;
            }

            case 3:
            {
				if(!db_ready)
				{
					printf("Database is not available. Create or update it first.\n");
					break;
				}

                printf("Enter the word to search: ");
                scanf("%29s", word);

                if(search_db(hash_table, word) == SUCCESS)
                {
                    printf("Search completed successfully!\n");
                }
                else
                {
                    printf("Word not found!\n");
                }
                break;
            }

            case 4:
            {
				if(!db_ready)
				{
					printf("Database is not available. Create or update it first.\n");
					break;
				}
				
                printf("Enter the backup filename: ");
                scanf(" %29[^\n]", filename);

                if(save_db(hash_table, filename) == SUCCESS)
                {
                    printf("Database saved successfully!\n");
                }
                else
                {
                    printf("Database saving failed!\n");
                }
                break;
            }

            case 5:
			{
				if(update_done || create_done)
				{
					printf("Update operation not allowed.\n");
					break;
				}

				printf("Enter backup filename: ");
				scanf(" %29[^\n]", filename);

				if(update_db(hash_table, &head, filename) == SUCCESS)
				{
					update_done = 1;
					db_ready = 1;
					printf("Database restored successfully!\n");

					// Update does NOT call create_db internally.
				}
				else
				{
					printf("Database restoration failed!\n");
				}

				break;
			}

            case 6:
            {
                printf("Exiting Inverted Search...\n");
                return SUCCESS;
            }

            default:
            {
                printf("Invalid choice! Please select between 1 and 6.\n");
            }
        }
    }

    return SUCCESS;
}

int cli_to_list(Slist **head, char *argv[])
{
    int count = 0;

    // Find the last node
    Slist *tail = *head;

    while(tail != NULL && tail->link != NULL)
    {
        tail = tail->link;
    }

    // Traverse command line arguments
    for(int i = 0; argv[i] != NULL; i++)
    {
        // Check empty filename
        if(argv[i][0] == '\0')
        {
            printf("Empty filename ignored.\n");
            continue;
        }

        // Check filename length
        if(strlen(argv[i]) >= 30)
        {
            printf("%s : Filename too long. Ignored.\n", argv[i]);
            continue;
        }

        // Check .txt extension using strrchr()
        char *ext = strrchr(argv[i], '.');

        if(ext == NULL || strcasecmp(ext, ".txt") != 0)
        {
            printf("%s : Invalid extension. Ignored.\n", argv[i]);
            continue;
        }

        // Check duplicate filename
        Slist *temp = *head;
        int duplicate = 0;

        while(temp != NULL)
        {
            if(strcmp(temp->filename, argv[i]) == 0)
            {
                duplicate = 1;
                break;
            }

            temp = temp->link;
        }

        if(duplicate)
        {
            printf("%s : Duplicate file. Ignored.\n", argv[i]);
            continue;
        }

        // Check file availability
        FILE *fp = fopen(argv[i], "r");

        if(fp == NULL)
        {
            printf("%s : Unable to open file. Ignored.\n", argv[i]);
            continue;
        }

        fclose(fp);

        // Create new node
        Slist *newnode = malloc(sizeof(Slist));

        if(newnode == NULL)
        {
            printf("Memory allocation failed.\n");
            return FAILURE;
        }

        strcpy(newnode->filename, argv[i]);
        newnode->link = NULL;

        // Insert at the end
        if(*head == NULL)
        {
            *head = newnode;
            tail = newnode;
        }
        else
        {
            tail->link = newnode;
            tail = newnode;
        }

        count++;

        printf("%s : Added successfully.\n", argv[i]);
    }

    if(count == 0)
    {
        printf("\nNo valid files added.\n");
        return FAILURE;
    }

    return SUCCESS;
}