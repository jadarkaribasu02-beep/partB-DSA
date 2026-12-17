#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int key;
    struct Node *left, *right;
};

struct Node *insert(struct Node *r, int k)
{
    if (r == NULL)
    {
        r = malloc(sizeof(struct Node));
        r->key = k;
        r->left = r->right = NULL;
    }
    else if (k < r->key)
    {
        r->left = insert(r->left, k);
    }
    else if (k > r->key)
    {
        r->right = insert(r->right, k);
    }
    return r;
}

void preorder(struct Node *r)
{
    if (r)
    {
        printf("%d", r->key);
        preorder(r->left);
        preorder(r->right);
    }
}

void postorder(struct Node *r)
{

    if (r)
    {
        postorder(r->left);
        postorder(r->right);
        printf("%d", r->key);
    }
}

void inorder(struct Node *r)
{
    if (r)
    {
        inorder(r->left);
        printf("%d", r->key);
        inorder(r->right);
    }
}

int search(struct Node *r, int k)
{
    if (!r)
        return 0;
    if (r->key == k)
        return 1;

    return search(k < r->key ? r->left : r->right, k);
}

int main()
{
    struct Node *root = NULL;
    int ch, k;

    while (1)
    {
        printf("\n1.insert 2.preorder 3.postorder 4.inorder 5.search 6.exit");
        scanf("%d", &ch);

        if (ch == 6)
            break;

        switch (ch)
        {
        case 1:
            printf("enter key:");
            scanf("%d", &k);
            root = insert(root, k);
            break;

        case 2:
            preorder(root);
            break;
        case 3:
            postorder(root);
            break;
        case 4:
            inorder(root);
            break;
        case 5:
            printf("enter key value");
            scanf("%d", &k);
            printf(search(root, k) ? "found\n" : "not found\n");
            break;
        default:
            printf("invalid choice\n");
        }
    }
    return 0;
}