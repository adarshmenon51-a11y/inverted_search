#include "inverted.h"

int display_db(hash_t *arr)
{
    printf("+-------+------------+----------------------+------------+--------------------------------+\n");
    printf("| Index | File Count | Word                 | Word Count | File Name                      |\n");
    printf("+-------+------------+----------------------+------------+--------------------------------+\n");

    for(int i = 0; i < 28; i++)
    {
        if(arr[i].link != NULL)
        {
            mainnode_t *mtemp = arr[i].link;

            while(mtemp != NULL)
            {
                subnode_t *stemp = mtemp->sublink;

                while(stemp != NULL)
                {
                    printf("| %-5d | %-10d | %-20s | %-10d | %-30s |\n", i, mtemp->file_count, mtemp->word, stemp->word_count, stemp->fname);
                    stemp = stemp->link;
                }

                mtemp = mtemp->link;
            }
        }
    }

    printf("+-------+------------+----------------------+------------+--------------------------------+\n");

    return SUCCESS;
}
