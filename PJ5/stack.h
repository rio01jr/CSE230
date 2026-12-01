#ifndef STACK_H
#define STACK_H

#include "data_structures.h"

pSTACK createStack(int capacity);
bool isEmpty(pSTACK stack);
void push(pSTACK stack, ELEMENT *element);
ELEMENT *pop(pSTACK stack);
void freeStack(pSTACK stack);

#endif