#include <bits/stdc++.h>
#include "AVLTree.h"

using namespace std;

Node::Node(int K, Thing D) {
    this->Key = K;
    this->D = D;
    this->fb = 0;
    this->Left = NULL;
    this->Right = NULL;
}

AVLTree::AVLTree() {
    this->Root = NULL;
    //for(int i=0; i<1000; i++) this->segmentos[i] = 0;
}
 
void AVLTree::RInOrder(Node* R, int* vet, int* i) {
    if(R) {
        AVLTree::RInOrder(R->Left, vet, i);
        //cout << R->key << " ";
        vet[*i] = R->Key;
        (*i)++;
        AVLTree::RInOrder(R->Right, vet, i);
    }
}

void AVLTree::InOrder(int* vet) {
    int i=0;
    AVLTree::RInOrder(Root, vet, &i);
}

void AVLTree::RPreOrder(Node* R) {
    if(R) {
        cout << R->h << " ";
        AVLTree::RPreOrder(R->Left);
        AVLTree::RPreOrder(R->Right);
    }
}

void AVLTree::PreOrder() {
    AVLTree::RPreOrder(Root);
}

void AVLTree::RPosOrder(Node* R) {
    if(R) {
        AVLTree::RPosOrder(R->Left);
        AVLTree::RPosOrder(R->Right);
        cout << R->Key << " ";
    }
}

void AVLTree::PosOrder() {
    AVLTree::RPosOrder(Root);
}

void AVLTree::RSE(Node** R) {
    Node* a = *R;
    Node* b = a->Right;
    a->Right = b->Left;
    b->Left = a;
    if(b->fb == 1) {
        a->fb = 0;
        b->fb = 0;
    }
    else {
        a->fb = 1;
        b->fb = -1;
    }
    *R = b;
}

void AVLTree::RSD(Node** R) {
    Node* a = *R;
    Node* b = a->Left;
    a->Left = b->Right;
    b->Right = a;
    if(b->fb == 1) {
        a->fb = 0;
        b->fb = 0;
    }
    else {
        a->fb = -1;
        b->fb = 1;
    }
    *R = b;
}

void AVLTree::RDE(Node** R) {
    Node* a = *R;
    Node* b = a->Right;
    Node* c = b->Left;
    a->Right = c->Left;
    b->Left = c->Right;
    c->Left = a;
    c->Right = b;

    if(c->fb == -1) {
        b->fb = 1;
        a->fb = 0;
    }
    else {
        if(c->fb == 1) {
            b->fb = 0;
            a->fb = -1;
        }
        else {
            a->fb = 0;
            b->fb = 0;
        }
    }
    c->fb = 0;
    *R = c;
}

void AVLTree::RDD(Node** R) {
    Node* a = *R;
    Node* b = a->Left;
    Node* c = b->Right;
    a->Left = c->Right;
    b->Right = c->Left;
    c->Left = b;
    c->Right = a;

    if(c->fb == -1) {
        b->fb = 0;
        a->fb = 1;
    }
    else {
        if(c->fb == 1) {
            b->fb = -1;
            a->fb = 0;
        }
        else {
            a->fb = 0;
            b->fb = 0;
        }
    }
    c->fb = 0;
    *R = c;
}

Node* AVLTree::RSearch(Node* R, int K) {
    if(!R || R->Key == K) {
        return R;
    }
    // NÃ£o Ã© nulo e nÃ£o Ã© ele

    if(K < R->Key) {
        return AVLTree::RSearch(R->Left, K);
    }
    // SÃ³ pode estar Ã  direita
    return AVLTree::RSearch(R->Right, K);
}

Thing* AVLTree::Search(int K) {
    Thing* T = NULL;
    Node* N = AVLTree::RSearch(Root, K);

    if(N) {
        T = new Thing;
        *T = N->D;
    }
    return T;
}

bool AVLTree::RInsert(Node** R, Node* P, int K) {
    if(!(*R)) {
        *R = P;
        return true;
    }
    // nÃ£o Ã© NULL
    if(K < (*R)->Key) {
        if(AVLTree::RInsert(&(*R)->Left, P, K)) {
            if((*R)->fb == 1) {
                (*R)->fb = 0;
                return false;
            }
            if((*R)->fb == 0) {
                (*R)->fb = -1;
                return true;
            }
            // (*R)->fb == -1
            Node* b = (*R)->Left;
            if(b->fb == -1) {
                // RotaÃ§Ã£o Simples Ã  Direita
                AVLTree::RSD(R);
                return false;
            }
            // b->fb == 1
            // RotaÃ§Ã£o Dupla Ã  Direita
            AVLTree::RDD(R);
            return false;
        }
        // nÃ£o cresceu Ã  esquerda
        return false;
    }
    // vai para a direita
    if(AVLTree::RInsert(&(*R)->Right, P, K)) {
        if((*R)->fb == -1) {
            (*R)->fb = 0;
            return false;
        }
        if((*R)->fb == 0) {
            (*R)->fb = 1;
            return true;
        }
        // (*R)->fb == 1
        Node* b = (*R)->Right;
        if(b->fb == 1) {
            // RotaÃ§Ã£o Simples Ã  Esquerda
            AVLTree::RSE(R);
            return false;
        }
        // b->fb == -1
        // RotaÃ§Ã£o Dupla Ã  Esquerda
        AVLTree::RDE(R);
        return false;
    }
    return false;
}

void AVLTree::Insert(int K) {
    Node* P = new Node(K, K);
    Node** R = &Root;
    bool temp = AVLTree::RInsert(R, P, K);
}

int AVLTree::RHeight(Node* R) {
    if(!R) {
        return 0;
    }

    int hl = AVLTree::RHeight(R->Left);
    int hr = AVLTree::RHeight(R->Right);

    return (int)max(hl, hr) + 1;
}

int AVLTree::Height() {
    Node* R = Root;
    return AVLTree::RHeight(R);
}

Node* AVLTree::Max(Node* R) {
    if(!R || !R->Right) {
        return R;
    }

    return AVLTree::Max(R->Right);
}

Node* AVLTree::Min(Node* R) {
    if(!R || !R->Left) {
        return R;
    }



    return AVLTree::Max(R->Right);
}

bool AVLTree::RErase(Node** R, int K) {
    if(!(*R)) {
        return false;
    }
    // Tem NÃ³
    if(K < (*R)->Key) {
        if(AVLTree::RErase(&(*R)->Left, K)) {
            if((*R)->fb == -1) {
                (*R)->fb = 0;
                return true;
            }
            if((*R)->fb == 0) {
                (*R)->fb = 1;
                return false;
            }
            // (*R)->fb == 1
            Node* b = (*R)->Right;
            if(b->fb == 1) {
                // RotaÃ§Ã£o Simples Ã  Esquerda
                AVLTree::RSE(R);
                return true;
            }
            if(b->fb == 0) {
                AVLTree::RSE(R);
                return false;
            }
            // b->fb == -1
            AVLTree::RDE(R);
            return true;
        }
        // NÃ£o Reduziu a Sub-Ãrvore Esquerda
        return false;
    }
    if(K > (*R)->Key) {
        if(AVLTree::RErase(&(*R)->Right, K)) {
            if((*R)->fb == 1) {
                (*R)->fb = 0;
                return true;
            }
            if((*R)->fb == 0) {
                (*R)->fb = -1;
                return false;
            }
            // (*R)->fb == -1
            Node* b = (*R)->Left;
            if(b->fb == -1) {
                // RotaÃ§Ã£o Simples Ã  Direita
                AVLTree::RSD(R);
                return true;
            }
            if(b->fb == 0) {
                AVLTree::RSD(R);
                return false;
            }
            // b->fb == 1
            AVLTree::RDD(R);
            return true;
        }
        // NÃ£o Reduziu a Sub-Ãrvore Direita
        return false;
    }
    // Achou o NÃ³
    if(!(*R)->Left) {
        // NÃ£o tem filho Ã  esquerda
        Node* P = (*R);
        *R = (*R)->Right;
        delete P;
        return true;
    }
    // Tem filho Ã  esquerda
    if(!(*R)->Right) {
        // NÃ£o tem filho Ã  direita
        Node* P = (*R);
        *R = (*R)->Left;
        delete P;
        return true;
    }
    // Ã ele e tem dois filhos
    Node* P = AVLTree::Max((*R)->Left);
    swap((*R)->Key, P->Key);
    swap((*R)->D, P->D);
    if(AVLTree::RErase(&(*R)->Left, K)) {
        if((*R)->fb == -1) {
            (*R)->fb = 0;
            return true;
        }
        if((*R)->fb == 0) {
            (*R)->fb = 1;
            return false;
        }
        // (*R)->fb == 1
        Node* b = (*R)->Right;
        if(b->fb == 1) {
            // RotaÃ§Ã£o Simples Ã  Esquerda
            AVLTree::RSE(R);
            return true;
        }
        if(b->fb == 0) {
            AVLTree::RSE(R);
            return false;
        }
        // b->fb == -1
        AVLTree::RDE(R);
        return true;
    }
    // NÃ£o Reduziu a Sub-Ãrvore Esquerda
    return false;
}

void AVLTree::Erase(int K) {
    AVLTree::RErase(&Root, K);
}

void AVLTree::RInverte(Node* R) {
    if(R) {
        AVLTree::RInverte(R->Left);
        AVLTree::RInverte(R->Right);
        swap(R->Left, R->Right);
    }
}

void AVLTree::Inverte() {
    AVLTree::RInverte(Root);
}

int AVLTree::Rsize(Node* R) {
    if(!R) return 0;
    return 1 + AVLTree::Rsize(R->Left) + AVLTree::Rsize(R->Right);
}

int AVLTree::size() {
    return AVLTree::Rsize(Root);
}

void AVLTree::alturizar(Node* R){
    if(R) {
        AVLTree::alturizar(R->Left);
        R->h = AVLTree::RHeight(R);
        AVLTree::alturizar(R->Right);
    }
}

void AVLTree::prinTree() {
    AVLTree::alturizar(Root);
    int h = AVLTree::Height();
    int n = pow(2, h) - 1;
    vector<Node*> nodes(n, nullptr); 
    queue<Node*> q;
    q.push(Root);
    int id = 0;
    while (!q.empty() && id < n) {
        Node* atual = q.front(); q.pop();
        nodes[id++] = atual;
        if (atual) {
            q.push(atual->Left);
            q.push(atual->Right);
        } else {
            q.push(nullptr);
            q.push(nullptr);
        }
    }

    int alt = 0, count = 1, pos = 0;
    while (pos < n) {
        int espaco = pow(2, h - alt) - 1;
        cout << string(espaco * 2, ' ');
        for (int i = 0; i < count && pos < n; ++i, ++pos) {
            if (nodes[pos]) cout << setw(2) << nodes[pos]->Key;
            else cout << "  ";
            if (i != count - 1)
                cout << string((pow(2, h - alt + 1) - 1) * 2, ' ');
        }
        cout << endl << endl;
        ++alt;
        count *= 2;
    }
}

int alt_max;

signed main() {
    system("cls");
    int x[] = {41, 20, 65, 11, 29, 50, 91, 1, 15, 27, 32, 45, 55, 72, 99};
    AVLTree tree;

    for(int i=0; i<15; i++) {
        tree.Insert(x[i]);
    }
    
    //tree.Erase(72);
    //tree.Erase(15);
    tree.prinTree();
    return 0;
    
}