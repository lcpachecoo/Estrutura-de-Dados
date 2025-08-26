#include <iostream>
#include <bits/stdc++.h>
using namespace std;

int aux;

void SelectionSort(int* v, int n)
{
    int i, j, aux;

    for(i = 0; i < n; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(v[j] < v[i])
            {
                aux = v[i];
                v[i] = v[j];
                v[j] = aux;
            }
        }
    }

}

void InsertionSort(int* v, int n)
{
    int i, j, aux;

    for(i = 1; i < n; i++)
    {
        aux = v[i];
        for(j = i - 1; j >= 0 && aux < v[j]; j--)
        {
            v[j + 1] = v[j];
        }
        v[j + 1] = aux;
    }
}

void BubbleSort(int* v, int n)
{
    int i, j, aux;

    bool achou = true;
    for(i = 0; i < n - 1 && achou; i++)
    {
        achou = false;
        for(j = 0; j < (n - i) - 1; j++)
        {
            if(v[j] > v[j + 1])
            {
                swap(v[j], v[j + 1]);
                achou = true;
            }
        }
    }
}

void Merge(int* v, int ini, int m, int fim)
{
    int k = 0;
    int i, j, aux[fim - ini + 1];
    
    for(i = ini, j = m + 1; i <= m && j <= fim; k++)
    {
        if(v[i] < v[j])
        {
            aux[k] = v[i];
            i++;
        }
        else
        {
            aux[k] = v[j];
            j++;
        }
    }

    for(; i <= m; i++, k++) aux[k] = v[i];
    for(; j <= fim; j++, k++) aux[k] = v[j];
    for(i = 0; i <= fim - ini; i++, ini++) v[ini] = aux[i];
}

void MergeSort(int* v, int i, int f)
{
    if(i < f)
    {
        int m = (i + f) / 2;
        MergeSort(v, i, m);
        MergeSort(v, m + 1, f);
        Merge(v, i, m, f);
    }
}

void Heapify(int* v, int n, int i)
{
    int l = 2*i + 1;
    int r = 2*i + 2;
    int maior = i;

    if(l <= n - 1 && v[l] > v[maior]) maior = l;
    if(r <= n - 1 && v[r] > v[maior]) maior = r;
    if(maior != i)
    {
        aux = v[i];
        v[i] = v[maior];
        v[maior] = aux;
        Heapify(v, n, maior);
    }
}

void BuildHeap(int* v, int n)
{
    int i;

    for(i = (n-1) / 2; i >= 0; i--)
    {
        Heapify(v, n, i);
    }
}

void HeapSort(int* v, int n)
{
    int i;
    BuildHeap(v, n);

    for(i = n - 1; i > 0; i--)
    {
        aux = v[i];
        v[i] = v[0];
        v[0] = aux;
        Heapify(v, i, 0);
    }
}

int Partition(int* v, int p, int f)
{
    int x = v[p];
    int i = p - 1;
    int j = f + 1;

    while(true)
    {
        do {i++;} while (v[i] < x);
        do {j--;} while (v[j] > x);
        

        if(i < j)
        {
            aux = v[i];
            v[i] = v[j];
            v[j] = aux;
        }
        else return j;
    }
}

void QuickSort(int* v, int p, int f)
{
    if(p < f)
    {
        int q = Partition(v, p, f);
        QuickSort(v, p, q);
        QuickSort(v, q + 1, f);
    }
}

void CoutingSort(int* v, int n, int D) //D é o maior elemento
{
    int c[D + 1];
    int i;

    for(i = 0; i <= D; i++)
    {
        c[i] = 0;
    }

    for(i = 0; i < n; i++)
    {
        c[v[i]]++;
    }

    for(i = 1; i <= D; i++)
    {
        c[i] = c[i - 1] + c[i];
    }

    int b[n];

    for(i = n - 1; i >= 0; i--)
    {
        b[c[v[i]] - 1] = v[i];
        c[v[i]]--;
    }

    for(i = 0; i < n; i++)
    {
        v[i] = b[i];
    }
}



void CoutingRadixSort(int* v, int n, int D) //D é a casa do digito
{
    int c[10];
    int i;
    
    for(i = 0; i < 10; i++)
    {
        c[i] = 0;
    }

    for(i = 0; i < n; i++)
    {
        c[(v[i] / D) % 10]++;
    }

    for(i = 1; i < 10; i++)
    {
        c[i] = c[i - 1] + c[i];
    }

    int b[n];

    for(i = n - 1; i >= 0; i--)
    {
        b[c[(v[i] / D) % 10] - 1] = v[i];
        c[(v[i] / D) % 10]--;
    }

    for(i = 0; i < n; i++)
    {
        v[i] = b[i];
    }
}

void RadixSort(int* v, int n, int D) //D é número de dígitos
{
    for (int i = 1; i <= D ; i *= 10) {
        CoutingRadixSort(v, n, i);
    }
}
