#include <iostream>
#include <cctype>
#include <cstdlib>
#include <string>
#include "data_structures.h"
#include "main.h"
#include "heap.h"
#include "graph.h"
#include "stack.h"
#include "util.h"

using namespace std;


/*This project is the essential part of a navigation system. It reads in either a directed graph or an
undirected graph G with n vertices and m edges from a file specified by the command-line (with
proper arguments). */

int main(int argc, char *argv[])
{

    

    if(argc < 4)
    {
        cerr << "Error: invalid number of arguments." << endl;
        cerr << "Use: " << argv[0] << " <InputFile> <GraphType> <Flag>" << endl;
        return 1;
    }
    int n = 0;
    int m = 0;

    ELEMENT **V = NULL;
    pNODE *ADJ = NULL;
  

    
    bool directed = false;
    string graphType = argv[2];

    if(graphType == "DirectedGraph")
    {
        directed = true;
    }
    else if(graphType == "UndirectedGraph")
    {
        directed = false;
    }
    else
    {
        cerr << "incorrect graph type input" << endl;
    }

    int flag = atoi(argv[3]); //convert argv[3] to int for the flag

    if(flag != 0 && flag != 1) //check flag is either a 0 or a 1
    {
        cerr << "Error: incorrect flag input" << endl;
    }
    
    bool is_read;
    if(directed)
    {
        is_read = readDirected(argv[1], flag, n, m, V, ADJ);
    }
    else
    {
        is_read = readUndirected(argv[1], flag, n, m, V, ADJ);
    }
    if(!is_read)
    {
        cerr << "Error: could not read file" << endl;
    }
    
    FILE *initOutput = fopen("output.txt", "w");
    fclose(initOutput);

   string usrIn;

   //take user input from the terminal
    while(cin >> usrIn)
    {
        for(char& c : usrIn)
        {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        
        if(usrIn == "stop")
        {
            break;
        }

        else if(usrIn == "printadj")
        {
            printADJ(n, ADJ);
        }

        else if(usrIn == "singlepair")
        {
            int s, t;
            cin >> s;
            cin >> t;
            singlePair(n, ADJ, V, s, t);
        }

        else if(usrIn == "printpath")
        {
            int s, t;
            cin >> s;
            cin >> t;
            printPath(n, V, s, t);
        }
        else if(usrIn == "printlength")
        {
            int s, t;
            cin >> s;
            cin >> t;
            printLength(n, V, s, t);
        }
        else if(usrIn == "singlesource")
        {
            int s;
            cin >> s;
            singleSource(n, ADJ, V, s);
        }

        else 
        {
            InvalidInstruction();
        }

    }


    return 0;

}


void InvalidInstruction()
{
    cerr << "invalid instruction." << endl;
}
