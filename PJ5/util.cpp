#include "data_structures.h"
#include "util.h"
#include "stack.h"
#include <fstream>
#include <iostream>
using namespace std;


//declare and initialize a node
pNODE makeNode(int index, int u, int v, double w)
{

    pNODE node = new NODE; 
    node->index = index;
    node->u = u;
    node->v = v;
    node->w = w;
    node->next = nullptr;
    return node;

}

//if flag == 1 insert in back else insert in front
void insertNode(pNODE *ADJ, int from, pNODE node, int flag)
{

    if(flag == 1)
    {
        node->next = nullptr;
        if(ADJ[from] == nullptr)
        {
            ADJ[from] = node;
        }
        else
        {
            pNODE curr = ADJ[from];
            while (curr->next != nullptr)
            {
                curr = curr->next;
            }
            curr->next = node;
        }
    }
    else{
        node->next = ADJ[from];
        ADJ[from] = node;
    }
}

bool readDirected(const char *inputFile, int flag, int &n, int &m, ELEMENT **&V, pNODE *&ADJ)
{

    //cout << "reading a directed graph" << endl;

    int edgeIndex;
    int u;
    int v;
    double w;

    ifstream file(inputFile);

    if(!file)
    {
        cerr << "File could not open" << endl;
        return false;
    }
    file >> n;
    file >> m;

    V = new ELEMENT*[n + 1];

    //cout << "This is V:\n";

    for(int i = 1; i <= n; i++)
    {
        V[i] = new ELEMENT;
        V[i]->index = i;
        V[i]->color = WHITE;
        V[i]->key = 0;
        V[i]->pos = 0;
        V[i]->parent = 0;

        /*cout <<
        "index: " << V[i]->index << " | Color: " << V[i]->color << " | Key: " << V[i]->key << " | Pos: " << V[i]->pos << " | Parent: " << V[i]->parent << endl;*/
    }
    
    //cout << "V is initialized and set" << endl;

    ADJ = new pNODE[n + 1];
    for(int i = 0; i <= n; i++)
    {
        ADJ[i] = NULL;
    }
    for(int k = 0; k < m; k++)
    {
        file >> edgeIndex;
        file >> u;
        file >> v;
        file >> w;

        insertNode(ADJ, u, makeNode(edgeIndex, u, v, w), flag);
    }
    file.close();
    return true;
}

bool readUndirected(const char *inputFile, int flag, int &n, int &m, ELEMENT **&V, pNODE *&ADJ)
{
    int edgeIndex;
    int u;
    int v;
    double w;

    ifstream file(inputFile);

    if(!file)
    {
        //cerr << "File could not open" << endl;
        return false;
    }

    /*The first line contains two positive integers, representing the number of vertices n and number of edges m*/ 
    file >> n; //number of vertices
    file >> m; //number of edges
    
    V = new ELEMENT*[n + 1];
    for(int i = 1; i <= n; i++)
    {
        V[i] = new ELEMENT;
        V[i]->index = i;
        V[i]->color = WHITE;
        V[i]->key = 0;
        V[i]->pos = 0;
        V[i]->parent = 0;
    }

    ADJ = new pNODE[n + 1];
    for(int i = 0; i <= n; i++)
    {
        ADJ[i] = NULL;
    }
    for(int k = 0; k < m; k++)
    {

        file >> edgeIndex;
        file >> u;
        file >> v;
        file >> w;

        insertNode(ADJ, u, makeNode(edgeIndex, u, v, w), flag);
        insertNode(ADJ, v, makeNode(edgeIndex, v, u, w), flag);
    }

    file.close();
    return true;
}