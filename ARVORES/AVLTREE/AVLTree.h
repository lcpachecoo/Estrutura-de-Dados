#ifndef AVLTREE_H
#define AVLTREE_H

typedef int Thing;

class Node {
private:
    int Key;
    Thing D;
    int fb;
    Node* Left;
    Node* Right;
    int h;

public:
    Node(int K, Thing D);

friend class AVLTree;
};

class AVLTree {
private:
    Node* Root;
    //int segmentos[1000];

    static void RInOrder(Node* R, int* vet, int* i);
    static void RPreOrder(Node* R);
    static void RPosOrder(Node* R);
    static Node* RSearch(Node* R, int K);
    static bool RInsert(Node** R, Node* P, int K);
    static int RHeight(Node* R);
    static Node* Max(Node* R);
    static Node* Min(Node* R);
    static bool RErase(Node** R, int K);
    static void RInverte(Node* R);
    static int Rsize(Node* R);
    static void RSE(Node** R);
    static void RSD(Node** R);
    static void RDE(Node** R);
    static void RDD(Node** R);
    static void alturizar(Node* R);
    
public:
    AVLTree();
    void InOrder(int* vet);
    void PreOrder();
    void PosOrder();
    Thing* Search(int K);
    void Insert(int K);
    int Height();
    void Erase(int K);
    void Inverte();
    int size();
    void prinTree();
    
};

#endif