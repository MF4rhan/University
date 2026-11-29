#include <iostream>
#include <string>
using namespace std;
class bstNode
{
    public:
    int val;
    bstNode* left;
    bstNode* right;

    bstNode(int va) : val(va), left(nullptr), right(nullptr)
    {}
};

class avlNode
{
    public:
    int val;
    avlNode* left;
    avlNode* right;
    int height;

    avlNode(int va, int hei) : val(va), left(nullptr), right(nullptr), height(hei)
    {}

};

class AVL
{   
public:
    avlNode* root = nullptr;

    void insertVal(int val) //will be used for the bst->avl function.
    {
        root = insert(root, val);
    }

    int getMax(int val1, int val2)
    {
        if (val1 < val2)
        {
            return val2;
        }
        return val1;
    }

    int getHeight(avlNode* node)
    {
        if (node == nullptr)
        {
            return 0;
        }
        return node->height;
    }

    int getBalanceFactor(avlNode* root)
    {
        if (root == nullptr)
        {
            return 0;
        }
        return getHeight(root->left) - getHeight(root->right);
    }

    avlNode* right_LL_rotation(avlNode* unbalanced_node)
    {
        avlNode* new_root = unbalanced_node->left;
        avlNode* moved_subtree = new_root->right;

        new_root->right = unbalanced_node;
        unbalanced_node->left = moved_subtree;

        unbalanced_node->height = 1 + getMax(getHeight(unbalanced_node->left), getHeight(unbalanced_node->right));
        new_root->height = 1 + getMax(getHeight(new_root->left), getHeight(new_root->right));

        return new_root;
    }

    avlNode* left_RR_rotation(avlNode* unbalanced_node)
    {
        avlNode* new_root = unbalanced_node->right;
        avlNode* moved_subtree = new_root->left;

        new_root->left = unbalanced_node;
        unbalanced_node->right = moved_subtree;

        unbalanced_node->height = 1 + getMax(getHeight(unbalanced_node->left), getHeight(unbalanced_node->right));
        new_root->height = 1 + getMax(getHeight(new_root->left), getHeight(new_root->right));

        return new_root;
    }

    avlNode* insert(avlNode* root, int val)
    {
        if (root == nullptr)
        {
            return new avlNode(val, 1);
        }
        if (val < root->val)
        {
            root->left = insert(root->left, val);
        }
        else if (val > root->val)
        {
            root->right = insert(root->right, val);
        }
        else
        {
            return root;
        }

        root->height = 1 + getMax(getHeight(root->left), getHeight(root->right)); //always remember the +1 when updating height
        
        int balance_factor = getBalanceFactor(root);

        if (balance_factor > 1 && val < root->left->val) //LL
        {
            return right_LL_rotation(root);
        }
        if (balance_factor < -1 && val > root->right->val) //RR
        {
            return left_RR_rotation(root);
        }
        if (balance_factor > 1 && val > root->left->val) //LR
        {
            root->left = left_RR_rotation(root->left); //remember ->left
            return right_LL_rotation(root);
        }
        if (balance_factor < -1 && val < root->right->val) //RL
        {
            root->right = right_LL_rotation(root->right);
            return left_RR_rotation(root);
        }
        return root;
    }
};

// Standalone helper function to convert BST -> AVL:
    void bstToAvl(bstNode* bst_root, AVL& avl_tree)
    {
        if (bst_root == nullptr)
        {
            return;
        }

        avl_tree.insertVal(bst_root->val);
        bstToAvl(bst_root->left, avl_tree);
        bstToAvl(bst_root->right, avl_tree);
    }