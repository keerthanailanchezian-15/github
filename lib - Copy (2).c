#include<stdio.h>
#include<string.h>
#include<stdlib.h>
struct book{
    int id;
    char name[50];
    char author[50];
    float price;
};
void addbook();
void displaybooks();
void searchbook();
void updatebook();
void deletebook();
 int main()
 {
    int choice;
    while(1)
    {
        printf("\n==== LIBRARY MENU ===\n");
        printf("1. add books\n");
        printf("2.display all the books\n");
        printf("3.search the book\n");
        printf("4.update book\n");
        printf("5.delete book\n");
        printf("6.exit\n");
        printf("enter your choice\n");
        scanf("%d",&choice);

        switch(choice){
            case 1: addbook(); break;
            case 2:displaybooks(); break;
            case 3:searchbook(); break;
            case 4:updatebook(); break;
            case 5:deletebook(); break;
            case 6:exit(0);
            default: printf("invalid choice!\n");
        }
    }
 }
 void addbook(){
    FILE *fp;
    struct book b;
    fp=fopen("library.dat","ab");
    printf("enter book ID:\n");
    scanf("%d",&b.id);
    printf("enter book name:\n");
    scanf(" %[^\n]",b.name);
    printf("enter the author name\n");
    scanf("%[^\n]",b.author);
    printf("enter the price:\n");
    scanf("%f",&b.price);

    fwrite(&b,sizeof(b),1,fp);
    fclose(fp);
printf("\n book added successfully!\n");
}
void displaybooks()
{
    FILE *fp;
    struct book b;
    fp=fopen("library.dat","rb");
    printf("\n ==== BOOK LIST====\n");
    while(fread(&b, sizeof(b),1,fp)){
        printf("\n book ID:%d\n",b.id);
        printf("book name:%s\n",b.name);
        printf("author:%s \n",b.author);
        printf("price:%.2f\n",b.price);
    }
    fclose(fp);
}
void searchbook()
{
    FILE *fp;
    struct book b;
    int id,found=0;
    fp=fopen("library.dat","rb");
    printf("enter the ID to search:");
    scanf("%d",&id);
     while(fread(&b,sizeof(b),1,fp)){
        if(b.id == id){
            printf("\n book found !\n");
            printf("NAME:%s\n author:%s\n Price:%.2f\n",b.name,b.author,b.price);
            found=1;
            break;
             }
}
if(!found)
printf("book not found\n");
fclose(fp);
}
void updatebook()
{
    FILE *fp;
    struct book b;
    int id,found=0;
    long pos;
    fp=fopen("library.dat","rb+");
    printf("enter ID to update:");
    scanf("%d",id);
    while(fread(&b,sizeof(b),1,fp)){
        if(b.id== id){
            printf("enter the new name:");
            scanf("%[^\n]",b.name);
            printf("enter the new author");
            scanf("%[^\n]",b.author);
            printf("enter the new price");
            scanf("%f",&b.price);

            pos=ftell(fp)-sizeof(b);
            fseek(fp,pos,SEEK_SET);
            fwrite(&b,sizeof(b),1,fp);
            printf("updated sucessfully!");
            found=1;
            break;


        }
    }
    if(!found)
    printf("the book not found");
    fclose(fp);

}
void deletebook(){
    FILE *fp,*temp;
    struct book b;
    int id;
     fp=fopen("library.dat","rb");
     temp= fopen("temp.dat","wb");
     printf("enter ID to delete:");
     scanf("%d",&id);
     while(fread(&b,sizeof(b),1,fp))
     {
        if(b.id != id)
        fwrite(&b,sizeof(b),1,temp);
}
fclose(fp);
fclose(temp);
remove("library.dat");
rename("temp.dat","library.dat");

printf("book deleted successfully!");
}
