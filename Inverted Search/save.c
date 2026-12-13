#include "inverted.h"

int save_db(hash_t *arr, char *filename)
{
    FILE *fp = fopen(filename, "w");

    if(fp == NULL)
    {
        return FAILURE;
    }

    for(int i = 0; i < 28; i++)
    {
        mainnode_t *mtemp = arr[i].link;

        while(mtemp != NULL)
        {
            subnode_t *stemp = mtemp->sublink;

            while(stemp != NULL)
            {
                fprintf(fp, "#%d;%s;%d;%s;%d#\n", i, mtemp->word, mtemp->file_count, stemp->fname, stemp->word_count);

                stemp = stemp->link;
            }

            mtemp = mtemp->link;
        }
    }

    fclose(fp);

    return SUCCESS;
}
