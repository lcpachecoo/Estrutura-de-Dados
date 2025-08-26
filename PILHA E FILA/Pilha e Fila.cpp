#include <bits/stdc++.h>
#include <tuple>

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

/////// PILHA /////////

template <typename coisa> class stack
{
	
	node<coisa>* top;
	int n;
	
	public:

	stack()
	{
		top = 0;
		n = 0;
	}
	
	bool push(coisa T)
	{
		node<coisa>* P = node<coisa>::nodeMaker(T);
		if(!P) return false;
		
		P->next = top;
		top = P;
		n++;
		return true;
	}
	
	coisa TOP()
	{
		return top->D;
	}
	
	bool pop()
	{
	    if(n)
	    {
    	    node<coisa>* P = top;
    	    top = top->next;
    	    delete P;
    	    n--;
    	    return true;
	    }
	    return false;
	}
	
	bool empty()
	{
	    return !top;
	}
	
	int size()
	{
	    return n;
	}
};

/////// FILA ///////

template <typename coisa> class queue
{
    node<coisa>* head;
    node<coisa>* tail;
    int n;
    
    public:
    queue()
    {
        head = nullptr;
        tail = nullptr;
        n = 0;
    }
    
    bool push(coisa T)
    {
        node<coisa>* P = node<coisa>::nodeMaker(T);
		if(!P) return false;
		
		if(!head)
		{
		    head = tail = P;
		}
		else
		{
		    tail->next = P;
		    tail = P;
		}
		tail->next = nullptr;
		n++;
		return true;
    }
    
    coisa front()
    {
        return head->D;
    }
    
    bool pop()
    {
        if(n)
        {
            node<coisa>* P = head;
            head = head->next;
            delete P;
            n--;
            if(!head)
            {
                tail = nullptr;
            }
            return true;
        }
        return false;
    }
    
    bool empty()
    {
        return !n;
    }
};

bool compA(const std::tuple<int, char, int>& a, const std::tuple<int, char, int>& b)
{
    char corA = std::get<1>(a);
    char corB = std::get<1>(b); 

    
    if (corA == 'A' && corB != 'A') return true;
    if (corA != 'A' && corB == 'A') return false;

    if (corA == 'V' && corB != 'V') return true;
    if (corA != 'V' && corB == 'V') return false;

    if (corA == 'R' && corB != 'R') return true;
    if (corA != 'R' && corB == 'R') return false;

    if (corA == 'B' && corB != 'B') return true;
    if (corA != 'B' && corB == 'B') return false;

    return false;

}


int main()
{
	stack <char> torres[6];
	queue <std::tuple<int, char, int>> fichas[4];
	queue <std::tuple<int, char, int>> maosJoga[4];
	
	std::string s;
	int jogador, torre;
	int ordem[4];
	char cor;
	
	while(std::cin >> s)
	{
	    jogador = s[0] - '0';
	    cor = s[1];
	    torre = s[2] - '0';
	    
	    fichas[jogador - 1].push({jogador, cor, torre});
	    
	    switch (cor)
	    {
	        case 'A':
	            fichas[0].push({jogador, cor, torre});
	            break;
	        case 'V':
	            fichas[1].push({jogador, cor, torre});
	            break;
	        case 'R':
	           fichas[2].push({jogador, cor, torre});
	           break;
	        case 'B':
	            fichas[3].push({jogador, cor, torre});
	            break;
	        case 'P':
	            for(int i = 0, achei = 0; i < 4 && !achei; i++)
	            {
	                if(get<0>(fichas[i].front()) == jogador)
	                {
	                    fichas[i].push({jogador, cor, torre});
	                    achei++;
	                }
	            }
	    }
	}
    
    	
	for(int i = 0; i < 13; i++)
	{
	    for(int k = 0; k < 4; k++)
	    {
	        jogador = get<0>(fichas[k].front());
	        cor = get<1>(fichas[k].front());
	        torre = get<2>(fichas[k].front()) - 1;
	        if(cor != 'P')
	        {   
	            std::cout << k+i;
	            int tentativas = 0;
	            while(torres[torre].size() == 6 && tentativas != 6)
	            {
	                torre = (torre + 1) % 6;
	                tentativas++;
	            }
	            
	            if(tentativas == 6)
	            {
	                switch (cor)
    	            {
            	        case 'A':
            	            fichas[0].push({jogador, cor, torre});
            	            break;
            	        case 'V':
            	            fichas[1].push({jogador, cor, torre});
            	            break;
            	        case 'R':
            	           fichas[2].push({jogador, cor, torre});
            	           break;
            	        case 'B':
            	            fichas[3].push({jogador, cor, torre});
            	            break;
            	        case 'P':
            	            for(int i = 0, achei = 0; i < 4 && !achei; i++)
            	            {
            	                if(get<0>(fichas[i].front()) == jogador)
            	                {
            	                    fichas[i].push({jogador, cor, torre});
            	                    achei++;
            	                }
            	            }
            	    }
    	        }
    	    }
	        else
	        {
	           if(!torres[torre].empty()) torres[torre].pop();
            }
	            
	    }
	    std::cout << std::endl;
    	        
    	
    	fichas[0].pop();
    	fichas[1].pop();
    	fichas[2].pop();
    	fichas[3].pop();
    	
    }
	
	//problema na impressão, possivlemente na pilha
// 	for(int i = 0; i < 6; i++)
// 	{
// 	    for(int j = 0; j < 6; j++)
// 	    {
// 	        std::cout << torres[j].TOP() << " ";
// 	        torres[j].pop();
// 	    }
	    
// 	    std::cout << std::endl;
// 	}
	
    return 0;
}

/*
Jogador 2 (Representado por 2) — Fichas Azuis:
A6, A6, A6, A6, P6, A6, P6, A6, A6, A6, A6, A6, A6
Jogador 4 (Representado por 4) — Fichas Vermelhas:
R6, P6, P6, R6, R6, R6, R6, R6, R6, R6, R6, R6, R6
Jogador 3 (Representado por 3) — Fichas Roxas:
V6, V6, P6, P6, V6, V6, V6, V6, V6, V6, V6, V6, V6
Jogador 1 (Representado por 1) — Fichas Brancas:
P6, P6, B6, B6, B6, B6, B6, B6, B6, B6, B6, B6, B6

*/
