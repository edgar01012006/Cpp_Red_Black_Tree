#ifndef RBTREE_HPP
#define RBTREE_HPP

class RBTree {
    public:
        enum Color { RED, BLACK };

        struct Node {
            int key;
            Node* left;
            Node* right;
            Node* parent;
            Color color;
            
            Node(int key = 0, Node* left = nullptr, Node* right = nullptr, Node* parent = nullptr, Color color = Color::RED)
                : key { key }, left { left }, right { right }, parent { parent }, color { color } {}
        };

    private:
        Node* NIL{};
        Node* root{};

    public:
        RBTree();
        ~RBTree();

        Node* getRoot() const { return root; }
        Node* getNil() const { return NIL; }
        
        void leftRotate(Node* x);
        void rightRotate(Node* y);

        void insert(int key);
        void insertFixUp(Node* z);

        void clear(Node* root);
};

#endif