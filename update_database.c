#include "inverted.h"

int update_database(Hash_arr *arr)
{
    if(create_status==1 || update_status==1)
    {
        printf("Database is already created using create/update database, So update database failed.\n");
        return FAILURE;
    }
    char filename[100];
    printf("Enter the file name:");
    scanf("%99s",filename);

    if(strstr(filename,".txt")==NULL)   return FAILURE;

    FILE *fp;
    fp=fopen(filename,"r");
    if(fp==NULL)    return FAILURE;

    char word[1000];
    if(fscanf(fp,"%999s",word) != 1)
    {
        fclose(fp);
        return FAILURE;
    }
    if(strcmp(word,"**")!=0)    //magic string(key)
    {
        fclose(fp);
        return FAILURE;
    }
    while(fscanf(fp,"%s",word)!=EOF)
    {
        word[strcspn(word,"\n")]='\0';
        int len = strlen(word);
        if(len > 0 && word[len - 1] == '#')
            word[len - 1] = '\0';

        char *token=strtok(word+1,";");
        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }
        int index=atoi(token);

        token=strtok(NULL,";");
        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }
        char wordd[100];
        strcpy(wordd,token);

        token=strtok(NULL,";");
        if(token == NULL)
        {
            fclose(fp);
            return FAILURE;
        }
        int f_count=atoi(token);

        Main_node *mnew=malloc(sizeof(Main_node));
        if(mnew == NULL)
        {
            fclose(fp);
            return FAILURE;
        }
        mnew->word = malloc(strlen(wordd) + 1);
        if(mnew->word == NULL)
        {
            free(mnew);
            fclose(fp);
            return FAILURE;
        }
        strcpy(mnew->word,wordd);
        mnew->f_count=f_count;
        mnew->len=strlen(wordd);
        mnew->S_link=NULL;
        mnew->M_link=NULL;

        Sub_node *prev=NULL;
        while((token=strtok(NULL,";")) != NULL)
        {
            if(strcmp(token,"#") == 0)
                break;

            char fname[100];
            strcpy(fname,token);

            token=strtok(NULL,";");
            if(token == NULL)
            {
                fclose(fp);
                return FAILURE;
            }
            int w_count=atoi(token);

            Sub_node *snew=malloc(sizeof(Sub_node));
            if(snew == NULL)
            {
                fclose(fp);
                return FAILURE;
            }
            snew->f_name = malloc(strlen(fname) + 1);
            if(snew->f_name == NULL)
            {
                free(snew);
                fclose(fp);
                return FAILURE;
            }
            strcpy(snew->f_name,fname);
            snew->w_count=w_count;
            snew->link=NULL;    

            if(mnew->S_link==NULL)
                mnew->S_link=snew;
            else
                prev->link=snew;
            prev=snew;

        }
        mnew->M_link=arr[index].link;
        arr[index].link=mnew;

    }
    fclose(fp);
    update_status=1;
    return SUCCESS;
}
