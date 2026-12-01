#include "graph.h"
#include <fstream>

int lastSrc = 0;
int lastdest = 0;
void printADJ(int n, pNODE *ADJ)
{

    FILE *file = fopen("output.txt", "a");

    for(int i = 1; i <= n; i++)
    {
        fprintf(file, "ADJ[%d]:", i);
        for(pNODE currElement = ADJ[i]; currElement != NULL; currElement = currElement->next)
        {
            fprintf(file, "-->[%d %d: %4.2lf]", currElement->u, currElement->v, currElement->w);
            
        }
        fprintf(file, "\n");
        //std::cout << std::endl;
    }
    fclose(file);
}

void Djikstra(int n, pNODE *ADJ, ELEMENT **V, int source, int destination)
{

    for(int i = 1; i <= n; i++)
    {
        V[i]->key = DBL_MAX;
        V[i]->parent = 0;
        V[i]->color = WHITE;
    }

    V[source]->key = 0;


    HEAP *pHeap = new HEAP;
    pHeap->capacity = n;
    pHeap->size = 0;
    pHeap->H = new pELEMENT[n+1];
    buildHeap(pHeap, V);

    while(pHeap->size > 0)
    {

        ELEMENT *u = extractMin(pHeap);

        if(u->key == DBL_MAX) {break;}
        if(u->index == destination) {break;}

        for(pNODE curr = ADJ[u->index]; curr != nullptr; curr = curr->next)
        {

            ELEMENT *v = V[curr->v];

            if(v->pos != 0 && v->key > u->key + curr->w)
            {
                v->parent = u->index;
                decreaseKey(pHeap, v->pos, u->key + curr->w);
            }
        }
    }
    delete[] pHeap->H;
    delete pHeap;
}

void printPath(int n, ELEMENT **V, int s, int t)
{

    //std::cout << "printing path" << std::endl;
    

    if(s != lastSrc || (lastdest != 0 && t != lastdest)) {return;}

    bool can_reach = (s == t) || (V[t]->key < DBL_MAX && V[t]->parent != 0);

    if(!can_reach)
    {
        printf("There is no path from %d to %d\n", s, t);
        
        return;
    }

    pSTACK stack = createStack(n);
    for(int i = t; i != 0; i = V[i]->parent)
    {
        push(stack, V[i]);
        if(i == s)
        {
            break;
        }
    }

    printf("The shortest path from %d to %d is:\n", s, t);

    while(!isEmpty(stack))
    {
        ELEMENT *element = pop(stack);
        printf("[%d: %8.2lf]", element->index, element->key);

        if(!isEmpty(stack))
        {
            printf("-->");
        }
        
    }
    printf("\n");
    //std::cout << std::endl;
    freeStack(stack);
    //fclose(file);
}
void printLength (int n, ELEMENT **V, int s, int t)
{

    

   bool reachable = (s == t) || (V[t]->key < DBL_MAX && V[t]->parent != 0);

   if(!reachable)
   {
        printf("There is no path from %d to %8.3lf\n", s, V[t]->key);
        
        return;
   }

   printf("The length of the shortest path from %d to %d %8.2lf\n", s, t, V[t]->key);
   //fclose(file);
}

void singleSource(int n, pNODE *ADJ, ELEMENT **V, int source)
{

    lastSrc = source;
    lastdest = 0;
    Djikstra(n, ADJ, V, source, 0);

}
void singlePair(int n, pNODE *ADJ, ELEMENT **V, int source, int destination)
{
    lastSrc = source;
    lastdest = destination;
    Djikstra(n, ADJ, V, source, destination);
}