#include "BSTree.hpp"
using namespace std;

namespace BinTree {
    BSTree::BSTree() {
        root = nullptr;
    }

    BSTree::BSTree(const BSTree &tree) {
        root = copyRecursive(tree.root);
    }

    BSTree &BSTree::operator=(const BSTree &tree) {
        if (this == &tree) {
            return *this;
        }

        clearRecursive(root);
        root = copyRecursive(tree.root);
        return *this;
    }

    BSTree::BSTree(BSTree &&tree) {
        root = tree.root;
        tree.root = nullptr;
    }

    BSTree &BSTree::operator=(BSTree &&tree) {
        if (this == &tree) {
            return *this;
        }

        clearRecursive(root);
        root = tree.root;
        tree.root = nullptr;
        return *this;
    }

    BSTree::~BSTree() {
        clearRecursive(root);
    }

    void BSTree::saveRecursive(Node* current, ofstream& file) {
        if (current == nullptr) {
            return;
        }

        file << current->data << " ";
        saveRecursive(current->left,file);
        saveRecursive(current->right,file);
    }

    Node *BSTree::copyRecursive(Node *current) {
        if (current == nullptr) {
            return nullptr;
        }

        Node *node = new Node;
        node->data = current->data;
        node->left = copyRecursive(current->left);
        node->right = copyRecursive(current->right);
        return node;
    }

    Node *BSTree::deleteRecursive(Node *current, int value) {
        if (current == nullptr) {
            return nullptr;
        }

        else if (value < current->data) {
            current->left = deleteRecursive(current->left, value);
        }

        else if (value > current->data) {
            current->right = deleteRecursive(current->right, value);
        }

        else {
            if (current->left == nullptr && current->right == nullptr) {
                delete current;
                return nullptr;
            }

            else if (current->left == nullptr) {
                Node *a = current->right;
                delete current;
                return a;
            }

            else if (current->right == nullptr) {
                Node *a = current->left;
                delete current;
                return a;
            }

            else {
                Node *temp = current->right;

                while (temp->left != nullptr) {
                    temp = temp->left;
                }

                current->data = temp->data;
                current->right = deleteRecursive(current->right, temp->data);
            }
        }

        return current;
    }

    void BSTree::clearRecursive(Node *current) {
        if (current == nullptr) {
            return;
        }

        clearRecursive(current->left);
        clearRecursive(current->right);
        delete current;
    }

    bool BSTree::searchRecursive(Node *current, int value) {
        if (current == nullptr) {
            return false;
        }

        else if (current->data < value) {
            current = current->right;
            return searchRecursive(current, value);
        }

        else if (current->data > value) {
            current = current->left;
            return searchRecursive(current, value);
        }

        else {
            return true;
        }
    }

    Node* BSTree::insertRecursive(Node *current, int value) {
        if (current == nullptr) {
            current = new Node;
            current->data = value;
            current->left = nullptr;
            current->right = nullptr;
            return current;
        }

        else if (value < current->data) {
            current->left = insertRecursive(current->left, value);
        }

        else if (value > current->data) {
            current->right = insertRecursive(current->right, value);
        }

        return current;
    }

    void BSTree::PreorderRecursive(Node *current) {
        if (current == nullptr) {
            return;
        }

        cout << current->data << " ";
        PreorderRecursive(current->left);
        PreorderRecursive(current->right);
    }

    void BSTree::mergeRecursive(Node *current, BSTree &result) {
        if (current == nullptr) {
            return;
        }

        result.insert(current->data);
        mergeRecursive(current->left, result);
        mergeRecursive(current->right, result);
    }

    void BSTree::InorderRecursive(Node *current,ostream &out) const {
        if (current == nullptr) {
            return;
        }

        InorderRecursive(current->left,out);
        out << current->data << " ";
        InorderRecursive(current->right,out);
    }

    void BSTree::PostorderRecursive(Node *current) {
        if (current == nullptr) {
            return;
        }

        PostorderRecursive(current->left);
        PostorderRecursive(current->right);
        cout << current->data << " ";
    }

    ostream &operator<<(ostream &out, const BSTree &tree) {
        if (tree.root == nullptr) {
            out << "Пустое дерево";
        }

        else{tree.InorderRecursive(tree.root, out);}
        return out;
    }

    BSTree BSTree::merge(const vector<BSTree>& trees) {
        BSTree result;

        mergeRecursive(root, result);

        for (int i = 0; i < trees.size(); i++) {
            mergeRecursive(trees[i].root, result);
        }

        return result;
    }

    void BSTree::save(string file) {
        ofstream out(file);
        saveRecursive(root, out);
        out.close();
    }

    void BSTree::load(string file) {
        ifstream in(file);
        int value;
        while (in >> value) {
            insert(value);
        }

        in.close();
    }

    void BSTree::clear() {
        clearRecursive(root);
        root = nullptr;
    }

    void BSTree::remove(int value) {
        root = deleteRecursive(root, value);
    }

    void BSTree::search(int value) {
        bool m = searchRecursive(root, value);
        if (m) {
            cout << "Элемент существует в дереве";
        }

        else {
            cout << "Элемента  не существует в дереве";
        }
    }

    void BSTree::insert(int value) {
        root = insertRecursive(root, value);
    }

    void BSTree::PreorderPrint() {
        PreorderRecursive(root);
    }

    void BSTree::InorderPrint() {
        InorderRecursive(root, cout);
    }

    void BSTree::PostorderPrint() {
        PostorderRecursive(root);
    }
}