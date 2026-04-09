#include "inverted.h"

int search_database(Hash_arr *arr,char *word)
{
    int index;
    if(word[0]>='A' && word[0]<='Z')
        index=word[0]-'A';
    else if(word[0]>='a' && word[0]<='z')
        index=word[0]-'a';
    else if(isdigit(word[0]))
        index=26;
    else index=27;

    Main_node *temp=arr[index].link;
    while(temp)
    {
        if(strcmp(temp->word,word)==0)
        {
            printf("-------------------------------------------------------------\n");
            printf("Word Found:\n");
            printf("file count=%d\n",temp->f_count);
            Sub_node *stemp=temp->S_link;
            while(stemp)
            {
                printf("File name: %s ,Word count=%d\n",stemp->f_name,stemp->w_count);
                stemp=stemp->link;
            }
            printf("-------------------------------------------------------------\n");
            return SUCCESS;
        }
        temp=temp->M_link;
    }
    
    return FAILURE;
}
