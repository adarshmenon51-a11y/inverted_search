#include "inverted.h"
#include <ctype.h>

int create_db(Slist *head, hash_t *arr)
{
    if(head == NULL)
        return FAILURE;

    Slist *temp = head;

    while(temp != NULL)
    {
        // Open source file
        FILE *fp = fopen(temp->filename, "r");

        if(fp == NULL)
        {
            printf("Unable to open %s\n", temp->filename);
            temp = temp->link;
            continue;
        }

        char buffer[256];
        char word[30];

        // Read words from file
        while(fscanf(fp, "%255s", buffer) == 1)
        {
            int start = 0;
            int end = strlen(buffer) - 1;

            // Remove leading punctuation
            while(start <= end && !isalnum((unsigned char)buffer[start]))
            {
                start++;
            }

            // Remove trailing punctuation
            while(end >= start && !isalnum((unsigned char)buffer[end]))
            {
                end--;
            }

            int len = end - start + 1;

            // Ignore empty or oversized words
            if(len <= 0 || len >= 30)
                continue;

            // Convert word to lowercase
            for(int i = 0; i < len; i++)
            {
                word[i] = tolower((unsigned char)buffer[start + i]);
            }

            word[len] = '\0';

            // Calculate hash index
            int index;

            if(isalpha((unsigned char)word[0]))
                index = word[0] - 'a';

            else if(isdigit((unsigned char)word[0]))
                index = 26;

            else
                index = 27;

            // Traverse main nodes
            mainnode_t *mtemp = arr[index].link;
            mainnode_t *mprev = NULL;

            while(mtemp != NULL)
            {
                if(strcmp(mtemp->word, word) == 0)
                    break;

                mprev = mtemp;
                mtemp = mtemp->link;
            }

            // Main node not found: create it
            if(mtemp == NULL)
            {
                mainnode_t *newmain = malloc(sizeof(mainnode_t));

                if(newmain == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }

                strcpy(newmain->word, word);

                newmain->file_count = 0;
                newmain->sublink = NULL;
                newmain->link = NULL;

                // Insert main node
                if(arr[index].link == NULL)
                {
                    arr[index].link = newmain;
                }
                else
                {
                    mprev->link = newmain;
                }

                mtemp = newmain;
            }

            // Traverse subnodes
            subnode_t *stemp = mtemp->sublink;
            subnode_t *sprev = NULL;

            while(stemp != NULL)
            {
                if(strcmp(stemp->fname, temp->filename) == 0)
                    break;

                sprev = stemp;
                stemp = stemp->link;
            }

            // Subnode not found: create it
            if(stemp == NULL)
            {
                subnode_t *newsub = malloc(sizeof(subnode_t));

                if(newsub == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }

                strcpy(newsub->fname, temp->filename);

                newsub->word_count = 1;
                newsub->link = NULL;

                // Insert subnode
                if(mtemp->sublink == NULL)
                {
                    mtemp->sublink = newsub;
                }
                else
                {
                    sprev->link = newsub;
                }

                mtemp->file_count++;
            }
            else
            {
                // Word already exists in this file
                stemp->word_count++;
            }
        }

        fclose(fp);

        temp = temp->link;
    }

    return SUCCESS;
}
