#ifndef GRAPH_H
#define GRAPH_H

#include "data_structures.h"
#include "heap.h"
#include "stack.h"
#include <cstdio>
#include <iostream>
#include <cfloat>
#include <iomanip>

void printADJ(int n, pNODE *ADJ);
void singlePair(int n, pNODE *ADJ, ELEMENT **V, int source, int destination);
void printPath(int n, ELEMENT **V, int s, int t);
void singleSource(int n, pNODE *ADJ, ELEMENT **V, int source);
void printLength (int n, ELEMENT **V, int s, int t);
void Djikstra(int n, pNODE *ADJ, ELEMENT **V, int source, int destination);

#endif