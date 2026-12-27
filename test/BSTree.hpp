#include <iostream>
#include <fstream>
#include <vector>
#include <string>

namespace BinTree {

    struct Node {
        int data;
        Node* left;
        Node* right;
    };

    class BSTree {
        Node* root = nullptr;
        void saveRecursive(Node* current, std::ofstream& file);
        Node* copyRecursive(Node* current);
        Node* deleteRecursive(Node* current, int value);
        void clearRecursive(Node* current);
        bool searchRecursive(Node* current, int value);
        Node* insertRecursive(Node* current, int value);
        void PreorderRecursive(Node* current);
        void PostorderRecursive(Node* current);
        void InorderRecursive(Node* current, std::ostream& out) const;
        void mergeRecursive(Node* current, BSTree& result);

    public:
        BSTree();
        BSTree(const BSTree& tree);
        BSTree(BSTree&& tree);

        BSTree& operator=(const BSTree& tree);
        BSTree& operator=(BSTree&& tree);

        ~BSTree();

        void insert(int value);
        void remove(int value);
        void clear();
        void search(int value);

        void PreorderPrint();
        void InorderPrint();
        void PostorderPrint();

        BSTree merge(const std::vector<BSTree>& trees);

        void save(std::string file);
        void load(std::string file);

        friend std::ostream& operator<<(
            std::ostream& out, const BSTree& tree
        );
    };
}