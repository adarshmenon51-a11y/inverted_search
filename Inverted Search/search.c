
#include "inverted.h"
#include <ctype.h>

int search_db(hash_t *arr, char *word)
{
    char search_word[30];

    // Convert search word to lowercase
    int len = strlen(word);

    if(len == 0 || len >= 30)
        return FAILURE;

    for(int i = 0; i < len; i++)
    {
        search_word[i] = tolower((unsigned char)word[i]);
    }

    search_word[len] = '\0';

    // Calculate hash index
    int index;

    if(isalpha((unsigned char)search_word[0]))
        index = search_word[0] - 'a';

    else if(isdigit((unsigned char)search_word[0]))
        index = 26;

    else
        index = 27;

    // Traverse main nodes at calculated index
    mainnode_t *mtemp = arr[index].link;

    while(mtemp != NULL)
    {
        if(strcmp(mtemp->word, search_word) == 0)
        {
            printf("+-------+------------+----------------------+------------+--------------------------------+\n");
            printf("| Index | File Count | Word                 | Word Count | File Name                      |\n");
            printf("+-------+------------+----------------------+------------+--------------------------------+\n");

            subnode_t *stemp = mtemp->sublink;

            while(stemp != NULL)
            {
                printf("| %-5d | %-10d | %-20s | %-10d | %-30s |\n", index, mtemp->file_count, mtemp->word, stemp->word_count, stemp->fname);
                stemp = stemp->link;
            }

            printf("+-------+------------+----------------------+------------+--------------------------------+\n");

            return SUCCESS;
        }

        mtemp = mtemp->link;
    }

    printf("\nWord '%s' not found in database.\n", word);

    return FAILURE;
}
