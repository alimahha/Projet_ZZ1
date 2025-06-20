#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

struct bst *bstCreateNode(int key)
{
    struct bst *new = (struct bst *)malloc(1 * sizeof(struct bst));
    new->key = key;
    new->left = NULL;
    new->right = NULL;
    return new;
}

int estvide(struct bst *root)
{
    return (root == NULL) ?: 0 : 1;
}

void bstInorderTraversal(struct bst *root)
{
    if (root == NULL)
    {
        return;
    }
    bstInorderTraversal(root->left);
    printf("%d ", root->key);
    bstInorderTraversal(root->right);
}

struct bst *bstInsert(struct bst *root, int key)
{
    if (root == NULL)
    {
        return bstCreateNode(key);
    }
    else
    {
        if (key < root->key)
        {
            root->left = bstInsert(root->left, key);
        }
        else
        {
            root->right = bstInsert(root->right, key);
        }
        return root;
    }
}

struct bst *bstMinValue(struct bst *root)
{
    return (root->left == NULL) ? root : bstMinValue(root->left);
}

struct bst *bstDelete(struct bst *root, int key)
{
    if (root == NULL)
    {
        return NULL;
    }
    else
    {
        if (root->key == key)
        {

            if (root->left == NULL && root->right == NULL)
            {
                free(root);
                return NULL;
            }
            else if (root->left != NULL && root->right == NULL)
            {
                struct bst *s = root->left;
                free(root);
                return s;
            }
            else if (root->left == NULL && root->right != NULL)
            {
                struct bst *s = root->right;
                free(root);
                return s;
            }
            else
            {
                int key2 = bstMinValue(root->right)->key;
                bstDelete(root, key2);
                struct bst *new = bstCreateNode(key2);
                new->left = root->left;
                new->right = root->right;
                free(root);
                return new;
            }
        }
        else
        {
            if (key < root->key)
            {
                root->left = bstDelete(root->left, key);
            }
            else
            {
                root->right = bstDelete(root->right, key);
            }
        }
    }
}

void bstFree(struct bst *root)
{
    if (root == NULL)
    {
        return;
    }
    else
    {
        bstFree(root->left);
        bstFree(root->right);
        free(root);
    }
}

void bstDisplay(struct bst *root)
{
    if (root == NULL)
    {
        return;
    }
    else
    {
        printf("%d [", root->key);
        bstDisplay(root->left);
        printf("] [");
        bstDisplay(root->right);
        printf("]]");
    }
}