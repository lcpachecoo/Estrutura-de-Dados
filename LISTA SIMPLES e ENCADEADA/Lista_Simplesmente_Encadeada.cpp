#include <bits/stdc++.h>
using namespace std;

template <typename coisa>
class node
{
    
    public:
    coisa D;
    node<coisa>* next;

    static node* nodeMaker(coisa T)
    {
        node<coisa>* P = new node<coisa>;
        P->D = T;
        P->next = nullptr; 
        return P;
    }
    
};

template <typename coisa>
class list_simp
{
    node<coisa>* head;
    node<coisa>* tail;
    node<coisa>* it;
    node<coisa>* lit;
    int n;
    
    public:
    /*
        construtor
        
        pushb
        pushe
        pushIt
        
        itpp
        itBeg
        
        clear
        
        destrutor
    */
    
    list_simp()
    {
        head = tail = it = lit = nullptr;    
        n = 0;
    }
    
    bool pushb(coisa t)
    {
        node<coisa>* p = node<coisa>::nodeMaker(t);
        if(!p) return false;
        
        p->next = head;
        head = p;
        
        if(p->next == it)
        {
            lit = p;
        }
        
        if(!tail)
        {
            tail = it = p;
        }
        
        n++;
        return true;
    }
    
    bool pushe(coisa t)
    {
        node<coisa>*p = node<coisa>::nodeMaker(t);
        if(!p) return false;
        
        
        if(tail)
        {
            //tem algo na lista
            tail->next = p;
            tail = p;
            
            if(p->next == it)
            {
                lit = p;
            }
        }
        else
        {
            //lista vazia
            head = tail = it = p;
        }
        n++;
        return true;
    }
    
    bool pushIt(coisa t)
    {
        
        node<coisa>* p = node<coisa>::nodeMaker(t);
        if(!p) return false;
        
        if(tail)
        {
            //lista nao vazia
            p->next = it->next;
            it->next = p;
            
            if(it == tail) tail = p;
        }
        else
        {
            //lista vazia
            head = tail = it = p;
            p->next = nullptr;
        }
        n++;
        return true;
    }
    
    void itpp()
    {
        if(it == tail)
        {
            it = head;
            lit = nullptr;
        }
        else
        {
            lit = it;
            it = it->next;
        }
    }
    
    void itBeg()
    {
        it = head;
        lit = nullptr;
    }
    
    void clear()
    {
        it = head;
        while(head)
        {
            head = head->next;
            delete it;
            it = head;
        }
        
        n = 0;
        head = tail = it = lit = nullptr;
    }
    
    int size()
    {
        return n;
    }
    
    coisa getIt()
    {
       
        return it->D;
        
    }
    
    void popIt()
    {
        if(it == head)
        {
            head = it->next;
            delete it;
            it = head;
            if(!head) tail = head;
        }
        else
        {
            lit->next = it->next;
            delete it;
            if(tail == it)
            {
                it = head;
                tail = lit;
                lit = nullptr;
            }
            else it = lit->next;
        }
        n--;
    }
    
    ~list_simp()
    {
        clear();
    }
};


int main()
{
    /*
        pushb
        pushe
        pushIt
        
        itpp
        itBeg
        
        clear
    */
    list_simp <int> l;
    l.pushb(1);
    l.pushb(2);
    l.pushb(3);
    
    l.itBeg();
    
    int tam = l.size();
    for(int i = 0; i < tam; i++)
    {
        cout << l.getIt() << " ";
        l.itpp();
    }
    

    return 0;
}