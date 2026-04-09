#include "inverted.h"

int display_database(Hash_arr *arr,int size)
{
    if(size==0 || arr==NULL)
        return FAILURE;
    printf("--------------------------------------------------------------------------------\n");
    printf("%-10s %-15s %-10s %-20s %-10s\n","Index","Word","F_count","F_name","W_count");
    printf("--------------------------------------------------------------------------------\n");
    for(int i=0;i<size;i++)
    {
        if(arr[i].link==NULL)
            continue;
        Main_node *temp=arr[i].link;
        while(temp)
        {
            printf("%-10d %-15s %-10d ",arr[i].index,temp->word,temp->f_count);
            Sub_node *temp2=temp->S_link;
            while(temp2)
            {
                printf("%-20s %-10d",temp2->f_name,temp2->w_count);
                temp2=temp2->link;
                if(temp2)
                    printf("\n%-10s %-15s %-10s ","","","");
            }
            temp=temp->M_link;
            printf("\n");
        }
    }
    printf("--------------------------------------------------------------------------------\n");
    return SUCCESS;
}
