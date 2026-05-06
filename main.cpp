#include <iostream>
#include <random>

int generatePriority() {
    static std::mt19937 rng(42);
    return rng();
}

struct Node {
    int id;
    int price;
    int priority;
    Node *left;
    Node *right;
    long long sum; //suma poddrzewa
    int size;

    Node(int given_id, int given_prce) {
        id = given_id;
        price = given_prce;
        priority = generatePriority();
        sum = given_prce;
        size = 1; //na starcie zawsze jeden nowy element

        left = nullptr;
        right = nullptr;
    }
};


void update(Node *u) {
    if(u == nullptr) return; //if there is nothing to update given

    u->sum = u->price;
    u->size = 1;

    if(u->left != nullptr) {
        u->sum = u->sum + u->left->sum;
        u->size += u->left->size;
    }
    if(u->right != nullptr) {
        u->sum = u->sum + u->right->sum;
        u->size += u->right->size;
    }
}

void split(Node *top, int splitID, Node *&left, Node *&right) {
    if (top == nullptr) {
        left = nullptr;
        right = nullptr; //if there is nothing to split
        return;
    }

    if (top->id <= splitID) {
        left = top;
        split(top->right, splitID, top->right, right);
    }
    else {
        right = top;
        split(top->left, splitID, left, top->left);
    }
    update(top);
}

Node *merge(Node *L, Node *R) {
    if (L == nullptr) return R;
    if (R == nullptr) return L;

    if (L->priority > R->priority) {
        //lewa gałąź bez zmian, modyfikacja prawej
        L->right = merge(L->right, R);
        update(L);
        return L;
    } else {
        R->left = merge(L, R->left);
        update(R);
        return R;
    }
}

void addProduct(Node *&root, int id, int price) {
    Node *L = nullptr;
    Node *R = nullptr;
    Node *Middle = nullptr;

    split(root, id, L, R);
    split(L, id - 1, L, Middle );

    if(Middle == nullptr) {
        //there was no such product, we create new one
        Middle = new Node(id, price);
    } else {
        //product existed, we change price
        Middle->price = price;
        update(Middle);
    }

    root = merge(merge(L, Middle), R);

}

void deleteProduct(Node *&root, int id) {
    Node *L = nullptr;
    Node *R = nullptr;
    Node *Middle = nullptr;

    split(root, id, L, R);
    split(L, id - 1, L, Middle);

    if (Middle != nullptr) {
        delete Middle;
    }

    root = merge(L, R);
}

void sumOfProducts(Node *&root, int id_min, int id_max) {
    Node *L = nullptr;
    Node *R = nullptr;
    Node *R_temporary = nullptr;
    Node *Middle = nullptr;

    split(root, id_min - 1, L, R_temporary);
    split(R_temporary, id_max, Middle, R);

    if(Middle == nullptr) {
        std::cout << 0 << std::endl;
    } else {
        std::cout << Middle->sum << std::endl;
    }

    root = merge(L, merge(Middle, R));
}

void printCount(Node *root) {
    if(root == nullptr) {
        std::cout << 0 << std::endl;
    } else {
        std::cout << root->size << std::endl;
    }
}

int main() {

    Node *root = nullptr;
    char command;

    while (std::cin >> command) {
        if (command == 'A') {
            int id, price;
            std::cin >> id >> price;
            addProduct(root, id, price);
        }
        else if (command == 'D') {
            int id;
            std::cin >> id;
            deleteProduct(root, id);
        }
        else if (command == 'S') {
            int id_min, id_max;
            std::cin >> id_min >> id_max;
            sumOfProducts(root, id_min, id_max);
        }
        else if (command == 'C') {
            printCount(root);
        }
    }
    return 0;
}