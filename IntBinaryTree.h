#ifndef INTBINARYTREE_H
#define INTBINARYTREE_H

#include <iostream>
#include <string>

class IntBinaryTree {
private:
   struct TreeNode {
      std::string value;
      TreeNode *left;
      TreeNode *right;
   };

   TreeNode *root;

   void insert(TreeNode *&, TreeNode *&);
   void destroySubTree(TreeNode *);
   void deleteNode(const std::string &, TreeNode *&);
   void makeDeletion(TreeNode *&);
   void displayInOrder(TreeNode *) const;
   void displayPreOrder(TreeNode *) const;
   void displayPostOrder(TreeNode *) const;

public:
   IntBinaryTree()     { root = nullptr; }

   ~IntBinaryTree()    { destroySubTree(root); }

   bool insertNode(const std::string &);
   bool searchNode(const std::string &) const;
   bool remove(const std::string &);
   bool modify(const std::string &, const std::string &);

   void displayInOrder() const     {  displayInOrder(root); }
   void displayPreOrder() const    {  displayPreOrder(root); }
   void displayPostOrder() const   {  displayPostOrder(root); }
};

void IntBinaryTree::insert(TreeNode *&nodePtr, TreeNode *&newNode) {
   if (!nodePtr)
      nodePtr = newNode;
   else if (newNode->value < nodePtr->value)
      insert(nodePtr->left, newNode);
   else
      insert(nodePtr->right, newNode);
}

bool IntBinaryTree::insertNode(const std::string &code) {
   if (searchNode(code))
      return false;

   TreeNode *newNode;

   newNode = new TreeNode;
   newNode->value = code;
   newNode->left = newNode->right = nullptr;

   insert(root, newNode);
   return true;
}

void IntBinaryTree::destroySubTree(TreeNode *nodePtr) {
   if (nodePtr) {
      if (nodePtr->left)
         destroySubTree(nodePtr->left);
      if (nodePtr->right)
         destroySubTree(nodePtr->right);
      delete nodePtr;
   }
}

bool IntBinaryTree::searchNode(const std::string &code) const {
   TreeNode *nodePtr = root;

   while (nodePtr)    {
      if (nodePtr->value == code)
         return true;
      else if (code < nodePtr->value)
         nodePtr = nodePtr->left;
      else
         nodePtr = nodePtr->right;
   }
   return false;
}

bool IntBinaryTree::remove(const std::string &code) {
   if (!searchNode(code))
      return false;
   deleteNode(code, root);
   return true;
}

bool IntBinaryTree::modify(const std::string &oldCode, const std::string &newCode) {
   if (!searchNode(oldCode))
      return false;
   if (oldCode == newCode)
      return true;
   // Reinsert the replacement to preserve BST ordering.
   if (!insertNode(newCode))
      return false;
   remove(oldCode);
   return true;
}

void IntBinaryTree::deleteNode(const std::string &code, TreeNode *&nodePtr) {
   if (!nodePtr)
      return;
   if (code < nodePtr->value)
      deleteNode(code, nodePtr->left);
   else if (code > nodePtr->value)
      deleteNode(code, nodePtr->right);
   else
      makeDeletion(nodePtr);
}

void IntBinaryTree::makeDeletion(TreeNode *&nodePtr) {
   TreeNode *tempNodePtr;

   if (!nodePtr)
      std::cout << "Cannot delete empty node.\n";
   else if (!nodePtr->right) {
      tempNodePtr = nodePtr;
      nodePtr = nodePtr->left;
      delete tempNodePtr;
   } else if (!nodePtr->left) {
      tempNodePtr = nodePtr;
      nodePtr = nodePtr->right;
      delete tempNodePtr;
   }
   else {
      tempNodePtr = nodePtr->right;

      while (tempNodePtr->left)
         tempNodePtr = tempNodePtr->left;

      tempNodePtr->left = nodePtr->left;
      tempNodePtr = nodePtr;

      nodePtr = nodePtr->right;
      delete tempNodePtr;
   }
}

void IntBinaryTree::displayInOrder(TreeNode *nodePtr) const {
   if (nodePtr) {
      displayInOrder(nodePtr->left);
      std::cout << nodePtr->value << std::endl;
      displayInOrder(nodePtr->right);
   }
}

void IntBinaryTree::displayPreOrder(TreeNode *nodePtr) const {
   if (nodePtr) {
      std::cout << nodePtr->value << std::endl;
      displayPreOrder(nodePtr->left);
      displayPreOrder(nodePtr->right);
   }
}

void IntBinaryTree::displayPostOrder(TreeNode *nodePtr) const {
   if (nodePtr) {
      displayPostOrder(nodePtr->left);
      displayPostOrder(nodePtr->right);
      std::cout << nodePtr->value << std::endl;
   }
}

#endif
