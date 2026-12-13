#include "inverted.h"

int update_db(hash_t *arr, Slist **head, char *filename)
{
    FILE *fp = fopen(filename, "r");

    if(fp == NULL)
    {
        printf("Unable to open backup file.\n");
        return FAILURE;
    }

    Slist *updated_list = NULL;

    char buffer[256];

    // Read backup records
    while(fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        int len = strlen(buffer);

        // Remove newline characters
        while(len > 0 && (buffer[len - 1] == '\n' || buffer[len - 1] == '\r'))
        {
            buffer[--len] = '\0';
        }

        // Validate record boundaries
        if(len < 2 || buffer[0] != '#' || buffer[len - 1] != '#')
        {
            fclose(fp);
            return FAILURE;
        }

        // Tokenize using # and ;
        char *fields[5];
        char *token = strtok(buffer, "#;");

        int count = 0;

        while(token != NULL && count < 5)
        {
            fields[count++] = token;
            token = strtok(NULL, "#;");
        }

        if(count != 5 || token != NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        // Extract numeric values
        char *endptr;

        long index = strtol(fields[0], &endptr, 10);

        if(*endptr != '\0' || index < 0 || index >= 28)
        {
            fclose(fp);
            return FAILURE;
        }

        long file_count = strtol(fields[2], &endptr, 10);

        if(*endptr != '\0' || file_count <= 0 || file_count > 2147483647L)
        {
            fclose(fp);
            return FAILURE;
        }

        long word_count = strtol(fields[4], &endptr, 10);

        if(*endptr != '\0' || word_count <= 0 || word_count > 2147483647L)
        {
            fclose(fp);
            return FAILURE;
        }

        // Validate field lengths
        if(strlen(fields[1]) == 0 || strlen(fields[1]) >= 30 || strlen(fields[3]) == 0 || strlen(fields[3]) >= 30)
        {
            fclose(fp);
            return FAILURE;
        }

        // Find main node
        mainnode_t *mtemp = arr[index].link;
        mainnode_t *mprev = NULL;

        while(mtemp != NULL)
        {
            if(strcmp(mtemp->word, fields[1]) == 0)
                break;

            mprev = mtemp;
            mtemp = mtemp->link;
        }

        // Create main node if not found
        if(mtemp == NULL)
        {
            mainnode_t *newmain = malloc(sizeof(mainnode_t));

            if(newmain == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(newmain->word, fields[1]);
            newmain->file_count = file_count;
            newmain->sublink = NULL;
            newmain->link = NULL;

            if(arr[index].link == NULL)
                arr[index].link = newmain;
            else
                mprev->link = newmain;

            mtemp = newmain;
        }
        else
        {
            // File count must remain consistent
            if(mtemp->file_count != file_count)
            {
                fclose(fp);
                return FAILURE;
            }
        }

        // Find subnode
        subnode_t *stemp = mtemp->sublink;
        subnode_t *sprev = NULL;

        while(stemp != NULL)
        {
            if(strcmp(stemp->fname, fields[3]) == 0)
                break;

            sprev = stemp;
            stemp = stemp->link;
        }

        // Create subnode if not found
        if(stemp == NULL)
        {
            subnode_t *newsub = malloc(sizeof(subnode_t));

            if(newsub == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(newsub->fname, fields[3]);
            newsub->word_count = word_count;
            newsub->link = NULL;

            if(mtemp->sublink == NULL)
                mtemp->sublink = newsub;
            else
                sprev->link = newsub;
        }
        else
        {
            // Duplicate record: update existing word count
            stemp->word_count = word_count;
        }

        // Check filename in updated_list
        Slist *utemp = updated_list;
        int duplicate = 0;

        while(utemp != NULL)
        {
            if(strcmp(utemp->filename, fields[3]) == 0)
            {
                duplicate = 1;
                break;
            }

            utemp = utemp->link;
        }

        // Insert filename if not already present
        if(duplicate == 0)
        {
            Slist *newnode = malloc(sizeof(Slist));

            if(newnode == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            strcpy(newnode->filename, fields[3]);
            newnode->link = NULL;

            if(updated_list == NULL)
            {
                updated_list = newnode;
            }
            else
            {
                Slist *temp = updated_list;

                while(temp->link != NULL)
                    temp = temp->link;

                temp->link = newnode;
            }
        }
    }

    fclose(fp);

    // Compare updated_list with original Slist
    Slist *temp = *head;
    Slist *prev = NULL;

    while(temp != NULL)
    {
        Slist *utemp = updated_list;
        int found = 0;

        while(utemp != NULL)
        {
            if(strcmp(temp->filename, utemp->filename) == 0)
            {
                found = 1;
                break;
            }

            utemp = utemp->link;
        }

        if(found)
        {
            // Delete matching node from original Slist
            Slist *del = temp;

            if(prev == NULL)
            {
                *head = temp->link;
                temp = *head;
            }
            else
            {
                prev->link = temp->link;
                temp = prev->link;
            }

            free(del);
        }
        else
        {
            prev = temp;
            temp = temp->link;
        }
    }

    // Free updated_list
    while(updated_list != NULL)
    {
        Slist *del = updated_list;
        updated_list = updated_list->link;
        free(del);
    }

    return SUCCESS;
}
