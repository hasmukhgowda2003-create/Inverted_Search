#include "inverted.h"

int save_database(Hash_arr *arr)
{
    char filename[100];
    printf("Enter the file name:");
    scanf("%s",filename);

    if(strstr(filename,".txt")==NULL)
        return FAILURE;

    FILE *fp;
    fp=fopen(filename,"w");
    if(fp==NULL)    return FAILURE;

    //store magic string at first
    fprintf(fp,"**\n");
    for(int i=0;i<28;i++)
    {
        if(arr[i].link!=NULL)
        {
            Main_node *temp=arr[i].link;
            while(temp)
            {
                fprintf(fp,"#");
                fprintf(fp,"%d",arr[i].index);
                fprintf(fp,";");
                fprintf(fp,"%s",temp->word);
                fprintf(fp,";");
                fprintf(fp,"%d",temp->f_count);
                fprintf(fp,";");
                Sub_node *stemp=temp->S_link;
                while(stemp)
                {
                    fprintf(fp,"%s",stemp->f_name);
                    fprintf(fp,";");
                    fprintf(fp,"%d",stemp->w_count);
                    fprintf(fp,";");
                    stemp=stemp->link;
                }   
                fprintf(fp,"#\n");
                temp=temp->M_link;
            }
        }
    }
    fclose(fp);
    return SUCCESS;

}