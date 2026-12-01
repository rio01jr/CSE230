#include "stack.h"


pSTACK createStack(int capacity)
{

    pSTACK stack = new STACK;
    stack->capacity = capacity;
    stack->top = 0;
    stack->H = new ELEMENT*[capacity];
    return stack;

}

bool isEmpty(pSTACK stack)
{
    return stack->top == 0;
}
void push(pSTACK stack, ELEMENT *element)
{

    if(stack->top >= stack->capacity)
    {
        return;
    }
    stack->H[stack->top++] = element;

}
ELEMENT *pop(pSTACK stack)
{

    if(stack->top == 0)
    {
        return nullptr;
    }

    return stack->H[--stack->top];

}
void freeStack(pSTACK stack)
{
    delete[] stack->H;
    delete stack;
}