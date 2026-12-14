
#include "inverted.h"

int save_db(hash_t *arr, char *filename)
{
    FILE *fp = fopen(filename, "w");

    if(fp == NULL)
    {
        printf("Unable to open backup file.\n");
        return FAILURE;
    }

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

            // Write main node details
            fprintf(fp, "#%d;%s;%d", i, mtemp->word, count);

            // Write all subnode details
            stemp = mtemp->sublink;

            while(stemp != NULL)
            {
                fprintf(fp, ";%s;%d",
                        stemp->fname,
                        stemp->word_count);

                stemp = stemp->link;
            }

            fprintf(fp, "#\n");

            mtemp = mtemp->link;
        }
    }

    fclose(fp);

    return SUCCESS;
}
