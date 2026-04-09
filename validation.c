#include "inverted.h"

int cla_validate(int argc, char *argv[],Node **head)
{
    int insert_count=0;
    for(int i=1;i<argc;i++)
    {
        FILE *fp;
        if(strstr(argv[i],".txt")==NULL)
            continue;
        fp=fopen(argv[i],"r");
        if(fp==NULL)
            continue;
        int ch;
        if((ch=fgetc(fp))==EOF)
        {
            fclose(fp);
            continue;
        }
        if(create_file_list(head,argv[i])==FAILURE)
        {
            printf("%s File inserting to list failed\n",argv[i]);
        }
        else
            insert_count++;
        fclose(fp);
    }
    if(insert_count==0)
        return FAILURE;
    if(insert_count!=(argc-1))
        return P_SUCCESS;
    return SUCCESS;
}
