#include <stdio.h>
#include <stdlib.h>
#include "abr.h"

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
    return (root == NULL) ? 0 : 1;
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
                // CAS AVEC DEUX ENFANTS - CORRECTION ICI
                int key2 = bstMinValue(root->right)->key;
                
                // ERREUR ÉTAIT ICI: vous appeliez bstDelete(root, key2) 
                // au lieu de bstDelete(root->right, key2)
                root->right = bstDelete(root->right, key2);
                
                // Remplacer la clé du nœud actuel par la clé du successeur
                root->key = key2;
                
                // Pas besoin de créer un nouveau nœud ni de libérer root
                return root;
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
            return root; // AJOUT: il faut retourner root dans ce cas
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