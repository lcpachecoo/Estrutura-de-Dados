
#ifndef BBTREE_H
#define BBTREE_H

#include <bits/stdc++.h>
using namespace std;

class Thing {
    
public:
    int K;
    int D;
    Thing() {}

    Thing(int K, int D){
        this->K = K;
        this->D = D;
    }
    friend class BBTree;
    friend class Node;

};

class Node {

public:
    int Key;
    Thing thing;
    Node* Left;
    Node* Right;

    Node() {}

    Node(int key, Thing thing) {
        this->Key = key;
        this->thing = thing;
        this->Left = NULL;
        this->Right = NULL; 
    }
    friend class BBTree;
    friend class Thing;
};

class BBTree {
	private: 
     Node* Root;
	 static void RInOrder(Node* R);
	 static void RPreOrder(Node* R);
	 static void RPosOrder(Node* R);
     static void InsertR(Node** R, Node* P, int K);
	 static Node* RSearch( Node* R, int K);
     static int heightR(Node* R);
     static Node* Max(Node* R);
     static Node* Min(Node* R);
     static Node* AntecessorR(Node* R, int K, Node* ant);
     static Node* SucessorR(Node* R, int K, Node* suc);
     static void RAOrder (Node* R);
     
	public:
     BBTree();
	 void InOrder();
	 void PreOrder();
	 void PosOrder();
     void Insert(int k);
     int Search(int K);
     int height();
     int Sucessor(int K);
     int Antecessor(int K);
     void AOrder();
};
#endif