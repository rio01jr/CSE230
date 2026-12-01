#ifndef UTIL_H
#define UTIL_H

#include "data_structures.h"

pNODE makeNode(int index, int u, int v, double w);
void insertNode(pNODE *ADJ, int from, pNODE node, int flag);
bool readDirected(const char *inputFile, int flag, int &n, int &m, ELEMENT **&V, pNODE *&ADJ);
bool readUndirected(const char *inputFile, int flag, int &n, int &m, ELEMENT **&V, pNODE *&ADJ);

#endif