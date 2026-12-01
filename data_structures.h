#ifndef DATA_STRUCTURES_H
#define DATA_STRUCTURES_H



/*implement graph representation using adjacency lists, a priority
queue (min-heap), a stack, and the graph algorithms related to Dijkstra’s shortest path algorithm*/



enum vColor {WHITE, GRAY, BLACK}; //for Dijkstra's algorithm

typedef struct TAG_VERTEX
{

    int index; //index of vertex in graph DOES NOT CHANGE
    enum vColor color; // color of vertex fo Dijkstra's
    double key; //value of vertex for Dijkstra's
    int pos; //index of vertex in heap-array,
    int parent; //index of parent vertex in graph

}VERTEX;

typedef struct TAG_NODE //edge
{

int index; //index of vertex in graph DOES NOT CHANGE
int u; //start vertex u
int v;  //end vertex v
double w; //weight of edge (u, v)
TAG_NODE *next; //pointer to next node in adjacency list

}NODE;

typedef VERTEX ELEMENT;
typedef ELEMENT *pELEMENT;

typedef struct TAG_HEAP{
    int size; //current size of the heap
    int capacity; //maximum size of the heap
    pELEMENT *H; // array of pointers to indices of the ELEMENT array 
}HEAP;

typedef struct TAG_STACK
{
    int capacity; //maximum size of struct
    int top; //index of top element in stack
    pELEMENT *H; //array of pointers to ELEMENTs
}STACK;

    typedef NODE *pNODE;
    typedef HEAP *pHeap;
    typedef STACK *pSTACK;
#endif 