#include <bits/stdc++.h>

using namespace std;
template<typename coisa>
class node{
    public:
    coisa D;
    node* next;
    node* prev;
    
    static node* nodemaker(coisa value){
        node<coisa>* P= new node;
        P->next=nullptr;
        P->prev=nullptr;
        P->D=value;
        return P;
    }
};

template <typename coisa>
class lista_dupla{
    node<coisa>* head;
    node<coisa>* tail;
    node<coisa>* it;
    int n;
    
    public:
    lista_dupla(){
        head=tail=it=nullptr;
        n=0;
    }
    
    bool push_back(coisa value)
    {
        node<coisa>*P= node<coisa>::nodemaker(value);
        if(!P) return false;
        
        if(!head) head=tail=it=P;
        else
        {
            tail->next=P;
            P->prev=tail;
            tail=P;
        }
        n++;
        return true;
    }
    bool push_front(coisa value)
    {
        node<coisa>* P= node<coisa>::nodemaker(value);
        if(!P) return false;
        
        if(!head) head=tail=it=P;
        else
        {
            P->next=head;
            head->prev=P;
            head=P;
        }
        n++;
        return true;
    }
    bool push_itfront(coisa value)
    {
        if(!it) return false;
        node<coisa>* P= node<coisa>::nodemaker(value);
        if(!P)return false;
        
        P->next=it->next;
        P->prev=it;
        
        if (it->next) it->next->prev = P;
        it->next = P;

        if (it == tail) tail = P;
        n++;
        return true;
    }
    bool push_itback(coisa value)
    {
        if(!it) return false;
        node<coisa>* P= node<coisa>::nodemaker(value);
        if(!P) return false;
        
        P->next=it;
        P->prev=it->prev;
        
        if(it->prev) it->prev->next = P;
        it->prev = P;
        
        if(it == head) head = P;
        n++;
        return true;
    }
    
    void itB()
    {
        it = head;
    }
    
    void itE()
    {
        it = tail;
    }
    
    
    bool pop_front()
    {
        if(!head) return false;
        node<coisa>* aux = head;
        if(head == tail)
        {
            head = tail = nullptr;
        }
        else
        {
            head = head->next;
            head->prev=nullptr;
        }
        
        delete aux;
        n--;
        return true;
    }
    
    bool pop_back()
    {
        if(!tail) return false;
        node<coisa>*aux = tail;
        
        if(tail == head)
        {
            head = tail = nullptr;
        }
        else
        {
            tail = tail->prev;
            tail->next = nullptr;
        }
        
        delete aux;
        n--;
        return true;
    }
    
    bool pop_it()
    {
        if(!it) return false;
        
        node<coisa>* aux = it;
        
        if(it == tail && it == head)
        {
            head = tail = it = nullptr;
        }
        else
        {
            if(it == head)
            {
                head = head->next;
                head->prev = nullptr;
                it = head;
            }
            else
            {
                if(it == tail)
                {
                    tail = tail->prev;
                    tail->next = nullptr;
                    it = it;
                }
                else
                {
                    it->prev->next = it->next;
                    it->next->prev = it->prev;
                    it = it->next;
                }
            }
        }
        
        
        delete aux;
        n--;
        return true;
    }
    
    coisa front(){
        return head->D;
    }
    coisa back(){
        return tail->D;
    }
    coisa icoisa(){
        return it->D;
    }
    
    void clear()
    {
        while(head)
        {
            node<coisa>* temp = head;
            head = head->next;
            delete temp;
        }
        
        n = 0;
        head = tail = it = nullptr;
    }
    
    ~lista_dupla()
    {
        clear();
    }
};


int main()
{
    lista_dupla<int> l;
    l.push_back(3);
    l.push_back(5);
    l.push_back(19);
    l.itB();
    l.pop_it();
    l.pop_it();
    cout << l.front();

    return 0;
}