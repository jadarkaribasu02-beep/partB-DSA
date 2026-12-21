#include <stdio.h>
#include <stdlib.h>

struct node{
    int key;
    struct node *left,*right;
}node;

struct node* insert(struct node *root,int key){
    if(root == NULL){
        root = (struct node*)malloc(sizeof(struct node));
        root->key = key;
        root->left = root->right=NULL;
    }else if(key<root->key){
        root->left = insert(root->left,key);

    }else if(key>root->key){
        root->right=insert(root->right,key);
    }else{
        printf("duplicate key ignored");
    }
    return root;
}

void preorder(struct node *root){
    if(root != NULL){

    printf("%d",root->key);
    preorder(root->left);
    preorder(root->right);
    }

}

void inorder(struct node *root){
    if(root != NULL){
        inorder(root->left);
        printf("%d",root->key);
        inorder(root->right);
    }
}

void postorder(struct node *root){
    if(root != NULL){
        postorder(root->left);
        postorder(root->right);
        printf("%d",root->key);
    }
}

struct node* search(struct node *root ,int key){
    while(root != NULL && root->key != key ){
        if(key<root->key){
            root = root->left;
        }else{
            root = root->right;
        }
    }
    return root;
} 


int main(){
    int ch,key;
    struct node *root = NULL;

    while(1){
        printf("1.add 2.pre 3.post 4.in 5.search 6.exit..");
        if(scanf("%d",&ch)!=1 || ch == 6){
            break;

        }

        if(ch>=2 && ch <=3 && root == NULL){
            printf("tree is empty:");
            continue;
        }

        switch(ch){
            case 1:
            printf("enter key to insrt");
            scanf("%d",&key);
            root =  insert(root,key);
            printf("\n");
            break;

            case 2:
            printf("preordr");
            preorder(root);
            printf("\n");
            break;

            case 3:
            printf("postorder");
            postorder(root);
            printf("\n");
            break;

            case 4:
            printf("inordr");
            inorder(root);
            printf("\n");
            break;

            case 5:
            printf("enter key to search:");
            scanf("%d",&key);
            if(search(root,key) != NULL){
                printf("key found",key);
            }else{
                printf("key not found:");
                break;
            }

            default:
            printf("invalid choicee");
        }
    }
    return 0;


}