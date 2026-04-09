#include "inverted.h"

int insert_last(Node **head,char *word)
{
    Node *new=malloc(sizeof(Node));
    if(new==NULL)
        return FAILURE;
    int len=strlen(word);
    new->f_name=malloc(sizeof(char)*(len+1));
    if(new->f_name==NULL)
    {
        free(new);
        return FAILURE;
    }
    strcpy(new->f_name,word);
    new->link=NULL;
    if(*head==NULL)
    {
        *head=new;
        return SUCCESS;
    }
    Node *temp=*head;
    while(temp->link)
    {
        temp=temp->link;
    }
    temp->link=new;

    return SUCCESS;
}

int print_list(Node *head)
{
    if(head==NULL)
        return FAILURE;
    while(head)
    {
        printf("%s ",head->f_name);
        head=head->link;
    }
    printf("\n");
    return SUCCESS;
}