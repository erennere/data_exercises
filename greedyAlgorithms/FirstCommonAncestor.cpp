#include <vector>
#include <iostream>
template <typename T>
class Node {
    Node* left;
    Node* right;
    T value;

public:
    friend const Node* findFirstCommonAncestor(
        const Node& n1,
        const Node& n2,
        const Node& root
    ) {
        const Node* ancestor = nullptr;
        std::vector<const Node*> stack{&root};
        while (!stack.empty()) {
            const Node* node = stack.back();
            stack.pop_back();
            if (node->isIn(n1) && node->isIn(n2)) {
                ancestor = node;
                if (node->left) stack.push_back(node->left);
                if (node->right) stack.push_back(node->right);
            }
        }
        return ancestor;
    }
    friend const Node* findFirstCommonAncestorFast(const Node& n1, const Node& n2, const Node& root){
        if (&root == &n1 || &root == &n2) return &root;
        const Node* left_pnt {root.left};
        const Node* right_pnt {root.right};
        if (left_pnt) left_pnt = findFirstCommonAncestorFast(n1, n2, *left_pnt);
        if (right_pnt) right_pnt = findFirstCommonAncestorFast(n1, n2, *right_pnt);

        if (left_pnt && right_pnt && left_pnt != right_pnt) return &root;
        return left_pnt ? left_pnt : right_pnt;
    }

    Node(const T& value, Node* left = nullptr, Node* right = nullptr)
        : value(value), left(left), right(right) {}
    const T& getValue() const { return value; }

    bool isIn(const Node& n2) const {
        std::vector<const Node*> stack{this};
        while (!stack.empty()) {
            const Node* node = stack.back();
            stack.pop_back();
            if (node == &n2) return true;
            if (node->left) stack.push_back(node->left);
            if (node->right) stack.push_back(node->right);
        }
        return false;
    }
};

int main() {
    Node<int> n3(3);
    Node<int> n4(4);
    Node<int> n2(2, &n3, &n4);

    Node<int> n5(5);
    Node<int> n6(6);
    Node<int> n1(1, &n5, &n6);
    
    Node<int> n7(7, &n2, &n1);
    Node<int> n9(9, &n7, nullptr);

    const Node<int>* a = findFirstCommonAncestorFast(n3, n4, n9);
    if (a) std::cout << "Ancestor value: " << (*a).getValue() << '\n';
    return 0;
}


