#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define size 20

struct part {
    char partno[30],name[30],modelno[30],desc[100];
    struct part *next;
}part;

struct part *table[size] = {NULL};

// has fun
int hash(char key[]){
    int sum = 0, i;

    for(i = 0;key[i];i++){
        sum += key[i];
        return sum% size;
    }
}

struct part *find(char key[],int *index ){
    int i;
    struct part *p;

    for(i = 0;i<size;i++){
        for(p =table[i];p != NULL; p=p->next ){
            if(!strcmp(p->partno,key)|| ! strcmp (p->modelno,key)){
                *index = i;
                return p;
            }
        }
    }
    return NULL;
}

void addpart(){
    struct part *p = malloc(sizeof(struct part));
    int index;

    printf("enter part no:");
    scanf("%s",p->partno);

    printf("enter part name");
    scanf("%s",p->name);

    printf("enter model no ");
    scanf("%s",p->modelno);

    printf("enter desc");
    scanf("%s",p->desc);

    index = hash(p->partno);
    p->next = table[index];
    table[index]= p;
    printf("part added succesfully:");


}

void search(){
    char key[20];
    struct part *p;
    int index = -1;

    printf("enter part or model no");
    scanf("%19s",key);

    p = find(key,&index);

    if(p == NULL){
        printf("part not found");
        return;
    }

    prinntf("\npart number : %s",p->partno);
    prinntf("part name: %s\n",p->name);
    printf("model number :%s\n",p->modelno);
    prinntf("desc: %s\n"p->desc);

}

void remove(){
    char key[30];
    struct part *p, *prev = NULL;
    int index  = -1;

    printf("enter model or part number:");
    scanf("%19s",key);

    p = find(key,&index);

    if(p == NULL){
        printf("part not found");
    }

    if(p == table[index]){
        table[index] = p->next;
    }else{
        prev  = table[index];
        while(prev->next != p){
            prev = prev->next;
            prev->next = p->next;
        }
    }
    free(p);
    printf("part removed succesfully:");
}

int main(){
    int choice;
    whiile(1){
        printf("\n1.add 2.remove 3.search 4.exit");
        printf("enter choice");
        scanf("%d",&choice);

        switch(choice){
            case 1: add();break;
            case 2: remove();break;
            case 3:search();break;
            case 4:exit(0);
            default:
            printf("invalid choice");
        }

    }
}