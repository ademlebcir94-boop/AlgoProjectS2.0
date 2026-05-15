#ifndef TREES_H
#define TREES_H

#include <stdio.h>
#include <stdbool.h>
#include "LLists&Queues.h"
#include "Stacks.h"


typedef struct TTree {
    char pname[50];
    char pdescription[200];
    char pbirthday[20];
    char pdeathday[20];
    struct TTree *left;
    struct TTree *right;
} TTree;


//-----------------------Main Functions----------------------------------------//

TTree* fillTree(FILE *f);

TTree* toTree(TStack *stk);

TTree* addNameBST(TTree *tr, char *name,char *description, char *DoB, char *DoD);

TTree* getInfoNameTree(TTree *tr, char *name);

TTree* updateNameBST(TTree *tr, char *name,char *newDesc, char *DoB, char *DoD);

TTree* deleteNameBST(TTree *tr, char *name);

TTree* traversalBSTpreOrder(TTree *tr);

TTree *traversalBSTinOrder  (TTree *tr);

void heightSizeBST(TTree *tr);

TTree* traversalBSTpostOrder(TTree *tr);

int countNodesRange(TTree *tr, int l, int h);

void lowestCommonAncestor(TTree *tr, char *word1, char *word2);

TTree* BSTMirror(TTree *tr);

TTree* inOrderSuccessor (TTree *tr, char *word);

TTree* BTSMerge(TTree *tr1, TTree *tr2);

bool isBalancedBST(TTree *tr);


#endif 