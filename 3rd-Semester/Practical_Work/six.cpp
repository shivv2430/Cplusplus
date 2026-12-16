
#include <iostream>
#include <string>
using namespace std;

// ========== BINARY SEARCH TREE ==========

struct BSTNode {
  int data;
  BSTNode *left, *right;

  BSTNode(int val) {
    data = val;
    left = right = NULL;
  }
};

// INSERT in BST
BSTNode *insert(BSTNode *root, int val) {
  if (root == NULL)
    return new BSTNode(val);

  if (val < root->data)
    root->left = insert(root->left, val);
  else if (val > root->data)
    root->right = insert(root->right, val);

  return root;
}

// SEARCH in BST
bool search(BSTNode *root, int key) {
  if (root == NULL)
    return false;

  if (root->data == key)
    return true;

  if (key < root->data)
    return search(root->left, key);

  return search(root->right, key);
}

// Find minimum node
BSTNode *findMin(BSTNode *root) {
  while (root->left != NULL)
    root = root->left;

  return root;
}

// DELETE in BST
BSTNode *deleteNode(BSTNode *root, int key) {
  if (root == NULL)
    return root;

  if (key < root->data)
    root->left = deleteNode(root->left, key);

  else if (key > root->data)
    root->right = deleteNode(root->right, key);

  else {
    // No left child
    if (root->left == NULL) {
      BSTNode *temp = root->right;
      delete root;
      return temp;
    }

    // No right child
    else if (root->right == NULL) {
      BSTNode *temp = root->left;
      delete root;
      return temp;
    }

    // Two children
    BSTNode *temp = findMin(root->right);
    root->data = temp->data;
    root->right = deleteNode(root->right, temp->data);
  }

  return root;
}

// INORDER Traversal
void inorder(BSTNode *root) {
  if (root == NULL)
    return;

  inorder(root->left);
  cout << root->data << " ";
  inorder(root->right);
}

// ========== TRIE DATA STRUCTURE ==========

struct TrieNode {
  TrieNode *child[26];
  bool isEnd;

  TrieNode() {
    isEnd = false;

    for (int i = 0; i < 26; i++)
      child[i] = NULL;
  }
};

// INSERT in Trie
void trieInsert(TrieNode *root, string word) {
  TrieNode *curr = root;

  for (char ch : word) {
    int index = ch - 'a';

    if (curr->child[index] == NULL)
      curr->child[index] = new TrieNode();

    curr = curr->child[index];
  }

  curr->isEnd = true;
}

// SEARCH in Trie
bool trieSearch(TrieNode *root, string word) {
  TrieNode *curr = root;

  for (char ch : word) {
    int index = ch - 'a';

    if (curr->child[index] == NULL)
      return false;

    curr = curr->child[index];
  }

  return curr->isEnd;
}

// PREFIX SEARCH in Trie
bool prefixSearch(TrieNode *root, string prefix) {
  TrieNode *curr = root;

  for (char ch : prefix) {
    int index = ch - 'a';

    if (curr->child[index] == NULL)
      return false;

    curr = curr->child[index];
  }

  return true;
}

// ========== MAIN FUNCTION ==========

int main() {

  // BST Operations
  BSTNode *root = NULL;

  int n, val;

  cout << "Enter number of BST nodes: ";
  cin >> n;

  cout << "Enter BST values: ";
  for (int i = 0; i < n; i++) {
    cin >> val;
    root = insert(root, val);
  }

  int key;

  cout << "\nEnter value to search in BST: ";
  cin >> key;

  if (search(root, key))
    cout << "Element found in BST\n";
  else
    cout << "Element not found in BST\n";

  cout << "Enter value to delete from BST: ";
  cin >> key;

  root = deleteNode(root, key);

  cout << "Inorder Traversal after deletion: ";
  inorder(root);
  cout << endl;

  // TRIE Operations
  TrieNode *trie = new TrieNode();

  int m;
  string word;

  cout << "\nEnter number of words: ";
  cin >> m;

  cout << "Enter words (lowercase): ";
  for (int i = 0; i < m; i++) {
    cin >> word;
    trieInsert(trie, word);
  }

  cout << "\nEnter word to search in Trie: ";
  cin >> word;

  if (trieSearch(trie, word))
    cout << "Word found in Trie\n";
  else
    cout << "Word not found in Trie\n";

  cout << "Enter prefix to search: ";
  cin >> word;

  if (prefixSearch(trie, word))
    cout << "Prefix found in Trie\n";
  else
    cout << "Prefix not found in Trie\n";

  return 0;
}
