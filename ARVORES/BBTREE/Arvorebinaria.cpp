#include <bits/stdc++.h>
#include "BBtree.h"

using namespace std;
 
BBTree::BBTree() {
	this->Root = NULL;
}

void BBTree::RPreOrder(Node* R) {
	if(R) {
		cout << R->Key << " ";
		BBTree::RPreOrder(R->Left);
		BBTree::RPreOrder(R->Right);
	}
}

void BBTree::PreOrder() {
	BBTree::RPreOrder(Root);
}

void BBTree::RPosOrder(Node* R) {
	if(R) {
		BBTree::RPosOrder(R->Left);
		BBTree::RPosOrder(R->Right);
		cout << R->Key << " ";
	}
}

void BBTree::PosOrder() {
	BBTree::RPosOrder(Root);
}

void BBTree::RInOrder(Node* R) {
    if(R) {
        BBTree::RInOrder(R->Left);
        cout << R->Key << " ";
        BBTree::RInOrder(R->Right);
    }
}

void BBTree::InOrder() {
    BBTree::RInOrder(Root);
}

void BBTree::RAOrder(Node* R) {
    if(R) {
        BBTree::RAOrder(R->Right);
        cout << R->Key << " ";
        BBTree::RAOrder(R->Left);
    }
}

void BBTree::AOrder() {
    BBTree::RAOrder(Root);
}

void BBTree::InsertR(Node** R, Node* P, int K){
    if(!*R){
        *R = P;
    }else{
        if(K<((*R)->Key)){
            BBTree::InsertR(&((*R)->Left),P,K);
        }else{
            BBTree::InsertR(&((*R)->Right),P,K);
        }
    }

}

void BBTree::Insert(int k){
    Thing* x = new Thing(k+1,k-1);
    Node* P = new Node(k,*x);
    Node** R = &Root;
    BBTree::InsertR(R, P, k);
}

Node* BBTree::RSearch(Node* R, int K) {
    if(!R || R->Key == K) {
        return R;
    }
    // Não é nulo e não é ele

    if(K < R->Key) {
        return BBTree::RSearch(R->Left, K);
    }
    // Só pode estar à direita
    return BBTree::RSearch(R->Right, K);
}

int BBTree::Search(int K) {
    Thing* T = NULL;
    Node* N = BBTree::RSearch(Root, K);
    int x= -1;
    if(N) {
        T = new Thing;
        *T = N->thing;
        x= N->Key;
    }
    return x;
}

int BBTree::heightR(Node* R){
    if(!R){
        return 0;
    }
    int hl = BBTree::heightR(R->Left);
    int hr = BBTree::heightR(R->Right);
    return max(hl,hr)+1;
}

int BBTree::height(){
    return BBTree::heightR(Root);
}

Node* BBTree::Max(Node* R){
    if(!R || !R->Right){
        return R;
    }
    return BBTree::Max(R->Right);
}

Node* BBTree::Min(Node* R){
    if(!R || !R->Left){
        return R;
    }
    return BBTree::Min(R->Left);
}

Node* BBTree::SucessorR( Node* R, int K, Node* suc){
    if(!R) return NULL;
    if(R->Key == K) {
        if(R->Right) {
            suc = BBTree::Min(R->Right);
        }
        return suc;
    }

    if(K < R->Key) {
        return BBTree::SucessorR(R->Left, K, R);
    }
    else {
        return BBTree::SucessorR(R->Right, K, suc);
    }
}

int BBTree::Sucessor(int K){
    Node* V = BBTree::SucessorR(Root, K, NULL);
    if(!V){
        return -1;
    }
    return V->Key;
}

Node* BBTree::AntecessorR(Node* R, int K, Node* ant){
    if(!R) return NULL;
    if(!R || R->Key==K){
        if(R->Left){
            ant = BBTree::Max(R->Left);
        }
        return ant;
    }

    if(K < R->Key) {
        return BBTree::AntecessorR(R->Left, K, ant);
    }
    else {
        return BBTree::AntecessorR(R->Right, K, R);
    }
}

int BBTree::Antecessor(int k){
    Node* V = BBTree::AntecessorR(Root, k, NULL);
    if(!V){
        return -1;
    }
    return V->Key;
}   

int main()
{
    BBTree tree;
    
    tree.Insert(5);
    tree.Insert(2);
    tree.Insert(12);
    tree.Insert(18);
    tree.Insert(11);
    tree.Insert(16);
    tree.Insert(19);
    cout<<"Pre-Order --> ";
    tree.PreOrder();
    cout<<endl;
    cout<<"Pos-Order --> ";
    tree.PosOrder();
    cout<<endl;
    cout<<"In-Order --> ";
    tree.InOrder();
    cout<<endl;
    cout<<"Decrescente --> ";
    tree.AOrder();
    cout<<endl;
    cout<<tree.Search(20);





    return 0;
}