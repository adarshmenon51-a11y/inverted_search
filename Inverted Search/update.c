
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
    char buffer[4096];

    // Read backup records
    while(fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        int len = strlen(buffer);

        // Remove newline characters
        while(len > 0 && (buffer[len - 1] == '\n' ||
                          buffer[len - 1] == '\r'))
        {
            buffer[--len] = '\0';
        }

        // Validate record boundaries
        if(len < 2 || buffer[0] != '#' || buffer[len - 1] != '#')
        {
            fclose(fp);
            return FAILURE;
        }

        // Remove ending #
        buffer[len - 1] = '\0';

        // Start tokenization after opening #
        char *token = strtok(buffer + 1, ";");

        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        int valid = 1;

        // Validate index
        for(int i = 0; token[i] != '\0'; i++)
        {
            if(token[i] < '0' || token[i] > '9')
            {
                valid = 0;
                break;
            }
        }

        if(!valid)
        {
            fclose(fp);
            return FAILURE;
        }

        int index = atoi(token);

        if(index < 0 || index >= 28)
        {
            fclose(fp);
            return FAILURE;
        }

        // Extract word
        char *word = strtok(NULL, ";");

        if(word == NULL || strlen(word) == 0 || strlen(word) >= 30)
        {
            fclose(fp);
            return FAILURE;
        }

        // Extract file count
        token = strtok(NULL, ";");

        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        valid = 1;

        for(int i = 0; token[i] != '\0'; i++)
        {
            if(token[i] < '0' || token[i] > '9')
            {
                valid = 0;
                break;
            }
        }

        if(!valid)
        {
            fclose(fp);
            return FAILURE;
        }

        int file_count = atoi(token);

        if(file_count <= 0)
        {
            fclose(fp);
            return FAILURE;
        }

        // Find main node
        mainnode_t *mtemp = arr[index].link;
        mainnode_t *mprev = NULL;

        while(mtemp != NULL)
        {
            if(strcmp(mtemp->word, word) == 0)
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

            strcpy(newmain->word, word);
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
            if(mtemp->file_count != file_count)
            {
                fclose(fp);
                return FAILURE;
            }
        }

        // Read subnodes according to file_count
        for(int i = 0; i < file_count; i++)
        {
            // Extract filename
            char *fname = strtok(NULL, ";");

            if(fname == NULL || strlen(fname) == 0 || strlen(fname) >= 30)
            {
                fclose(fp);
                return FAILURE;
            }

            // Extract word count
            char *wcount = strtok(NULL, ";");

            if(wcount == NULL)
            {
                fclose(fp);
                return FAILURE;
            }

            valid = 1;

            for(int j = 0; wcount[j] != '\0'; j++)
            {
                if(wcount[j] < '0' || wcount[j] > '9')
                {
                    valid = 0;
                    break;
                }
            }

            if(!valid)
            {
                fclose(fp);
                return FAILURE;
            }

            int word_count = atoi(wcount);

            if(word_count <= 0)
            {
                fclose(fp);
                return FAILURE;
            }

            // Find subnode
            subnode_t *stemp = mtemp->sublink;
            subnode_t *sprev = NULL;

            while(stemp != NULL)
            {
                if(strcmp(stemp->fname, fname) == 0)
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

                strcpy(newsub->fname, fname);
                newsub->word_count = word_count;
                newsub->link = NULL;

                if(mtemp->sublink == NULL)
                    mtemp->sublink = newsub;
                else
                    sprev->link = newsub;
            }
            else
            {
                stemp->word_count = word_count;
            }

            // Check filename in updated_list
            Slist *utemp = updated_list;
            int duplicate = 0;

            while(utemp != NULL)
            {
                if(strcmp(utemp->filename, fname) == 0)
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

                strcpy(newnode->filename, fname);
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

        // Check for extra fields
        if(strtok(NULL, ";") != NULL)
        {
            fclose(fp);
            return FAILURE;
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
