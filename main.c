/*Descripiton : Developed an Inverted Index Search System in C 
Using Data Structures concepts such as 
hash tables and linked lists to map keywords to document locations.

Date : 09/04/2026

Code Name : Inverted Search

Sample Output : Inverted Index Created Successfully.
                Word "data" found in:
                file1.txt -> 1 occurrence
                file2.txt -> 1 occurrence

Sample Input :  Enter number of files: 2

                Enter file names:

                file1.txt
                file2.txt


                file1.txt content:
                data structures and algorithms

                file2.txt content:
                data structures in c language

Enter word to search: data*/

#include "inverted.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int update_status = 0;
int create_status = 0;

int main(int argc,char* argv[])
{
    Node *head=NULL;
    if(argc>2)
    {
    int res;
    if((res=cla_validate(argc,argv,&head))==FAILURE)
    {
        printf("Validation failed\n");
        return 1;
    }
    else if(res==P_SUCCESS)
    {
        printf("Some files validation failed\n");
    }
    printf("File node-->");
    print_list(head);
    }
    int choice;
    int size= 28;
    Hash_arr arr[size];
    for(int i = 0; i < size; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }

    do
    {
        printf("1.Create Database\n2.Display Database\n3.Search Database\n4.Save Database\n5.Update Database\n6.Exit\n");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1:
            if(create_database(arr,head)==SUCCESS)
                printf("Database created successfully\n");
            else
                printf("Database creation failed\n");
            break;
        
        case 2: display_database(arr,size);
                break;

        case 3:
        {
            char word[100];
            printf("Enter the word:");
            scanf("%s",word);
            if(search_database(arr,word)==FAILURE)
                printf("Word not found\n");
            break;
        }

        case 4: if(save_database(arr)==FAILURE)
                    printf("Saving database FAIILED\n");
            break;

        case 5: if(update_database( arr)==FAILURE)
                printf("Update database FAILED\n");

            break;
        case 6: exit(0);

        default:printf("Invalid choice\n");
            break;
        }

    } while (choice!=6);
    

    return 0;
}
