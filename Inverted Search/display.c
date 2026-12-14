
#include "inverted.h"

int display_db(hash_t *arr)
{
    printf("+-------+------------+----------------------+-----------------------------------------------+\n");
    printf("| Index | File Count | Word                 | Files (Word Count)                            |\n");
    printf("+-------+------------+----------------------+-----------------------------------------------+\n");

    for(int i = 0; i < 28; i++)
    {
        mainnode_t *mtemp = arr[i].link;

        while(mtemp != NULL)
        {
            // Calculate actual file count
            int count = 0;

            subnode_t *stemp = mtemp->sublink;

            while(stemp != NULL)
            {
                count++;
                stemp = stemp->link;
            }

            // Display main node only once
            printf("| %-5d | %-10d | %-20s | ", i, count, mtemp->word);

            // Display all associated files
            stemp = mtemp->sublink;

            while(stemp != NULL)
            {
                printf("%s (%d)", stemp->fname, stemp->word_count);

                if(stemp->link != NULL)
                    printf(", ");

                stemp = stemp->link;
            }

            printf("\n");

            mtemp = mtemp->link;
        }
    }

    printf("+-------+------------+----------------------+-----------------------------------------------+\n");

    return SUCCESS;
}
