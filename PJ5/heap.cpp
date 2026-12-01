
#include "heap.h"
#include "data_structures.h"
#include <iostream>
#include <cmath>

using namespace std;

void buildHeap(HEAP *pHeap, ELEMENT **V)
{   
    if(pHeap->size == 0)    //check if heap is empty
    {
    pHeap->size = pHeap->capacity; //if heap empty set size to capacity
    }

    //cout << "Instruction: BuildHeap" << endl;
    for(int i = 1; i <= pHeap->size; i++) //insert elements into heap array and set their positions in the ELEMENT array
    {
        pHeap->H[i] = V[i]; //insert elements into heap array
        V[i]->pos = i; //set their positions in the ELEMENT array
    }
    for(int i = floor(pHeap->size / 2); i >= 1; i--) //start from last node with children and go up to root
    {
        minHeapify(pHeap, i); //call min Heapify on each node to keep min-Heap property
    }
    

}

void minHeapify(HEAP *pHeap, int i){

    int n = pHeap->size; //get n to avoid calling pHeap-size
    pELEMENT *H = pHeap->H; //get H to avoid calling pHeap-H
    while (true) 
    {
        int left = 2 * i; // left child index
        int right = 2 * i + 1; // right child index
        int min = i; //initialize min to current node index

//check for smallest among left, right, and node i

        //left
        if(left <= n && H[left]->key < H[min]->key)
        {
            min = left;
        }
        
        //right
        if(right <= n && H[right]->key < H[min]->key)
        {
            min = right;
        }

        //check if heap is finished
        if(min == i)
        {
            break; //heap is finished
        }
//swap the elements in heap
        /*int temp = H[i];
        H[i] = H[max];      used to swap elements in heap, but now using std::swap instead
        H[max] = temp;*/

        swap(H[i], H[min]);

         //continue loop until heap is finished

        H[i]->pos = i; //update positions of elements in Element array
        H[min]->pos = min; //update positions of elements in Element array 
        i = min; 

    }
}
void shiftUp(HEAP *pHeap, int i)
{

    pELEMENT *H = pHeap->H;
    while(i > 1 && H[i]->key < H[i / 2]->key)
    {
        swap(H[i], H[i / 2]);
        H[i]->pos = i;
        H[i / 2]->pos = i / 2;
        i /= 2;
    }

}

void printHeap(HEAP *pHeap){
    //cout << "Instruction: PrintHeap" << endl;
    //int size = 0;
    
    
    // check if the heap is NULL
    if(pHeap == NULL)
    {
    cerr << "Error: heap is NULL" << endl;
    return;
    }
    if(pHeap->size == 0)
    {
        cout << "Capacity = " << pHeap->capacity << ", "
        << "size = " << pHeap->size << endl;
        return;
    }
        
//get current size of the heap by counting elements in the heap array
        /*for(int i = 1; i <= pHeap->size; i++)
        {
            int index = pHeap->H[i];
            if(V[index] != NULL)
            {
             size++;  
            }
        }*/
    cout << "Capacity = " << pHeap->capacity << ", "
    << "size = " << pHeap->size << endl;

    for(int i = 1; i <= pHeap->size; i++)
    {

        cout << "H[" << i << "] = " << pHeap->H[i]->index << endl;
            
    }
}

pELEMENT extractMin(HEAP *Heap)
{
    //cout << "Instruction: ExtractMin" << endl;

    if(Heap->size == 0 )
    {
        cerr << "Error: heap is NULL" << endl;
        return nullptr;
    }

    if(Heap == NULL)
    {
        cerr << "Error: heap is empty" << endl;
        return NULL;
    }
    pELEMENT root = Heap->H[1];
    root->pos = 0;
    Heap->H[1] = Heap->H[Heap->size];
    Heap->size--;
    if(Heap->size > 0)
    {
        Heap->H[1]->pos = 1;
        minHeapify(Heap, 1);
    }
    return root;

}

void insert(HEAP *heap, ELEMENT *i)
{
    if(heap->size >= heap->capacity)
    {
        return;
    }
    heap->size++;
    heap->H[heap->size] = i;
    i->pos = heap->size;
    shiftUp(heap, i->pos);
}
void decreaseKey(HEAP *heap, int pos, double newKey)
{

    if(heap == NULL)
    {
        return;
    }
    heap->H[pos]->key = newKey;
    shiftUp(heap, pos);

}