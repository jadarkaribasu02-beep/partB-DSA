#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define size 20

struct emp {
    int no;
    char name[30], dept[30],desig[30];
    struct emp *next;
}emp;

struct emp *table[size];

int main(){
    int ch,no,found,i;
    char dept[30];
    struct  emp *e,*prev;

    while(1){
        printf("1.add 2. display 3.search 4.delete 5.exit:");
        scanf("%d",&ch);
        if( ch !=1 || ch == 5) break;

        if(ch >=1 && ch<=3){
            printf("enter emp no");
            scanf("%d",&no);
            prev = NULL;
            e=table[no % size];

            while( e !=NULL && e->no != no){
                prev = e;
                e=e->next;
            }
        }
        switch(ch){
            if(e != NULL){
                printf("duplicate emp no:");
                break;
            }

            printf("enter name:");
            scanf("%19s",e->name);

            printf("enter designation:");
            scanf("%s",e->desig);

            printf("enter the department:");
            scanf("%s",e->dept);

            e->next = table[no % size];
            table[no % size] = e;;
            printf('added succesfully');
            break;
        }
    }
}

