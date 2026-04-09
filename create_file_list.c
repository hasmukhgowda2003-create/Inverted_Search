#include "inverted.h"

int create_file_list(Node **head,char *word)
{
    if(insert_last(head,word)==FAILURE)
    {
        printf("Insert operation failed\n");
        return FAILURE;
    }
    return SUCCESS;
}
