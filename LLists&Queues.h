#ifndef LLISTS&QUEUES_H
#define LLISTS&QUEUES_H

#include <stdio.h>
#include <stdbool.h>

typedef struct TList {
    char pname[50];
    char pdescription[100];
    char pbirthday[20];
    char pdeathday[20];
    struct TList* next;
    struct TList* prev;  //for bidirectional lists
} TList;


/* Queue node */
typedef struct TQueue {
    TList *data;
    struct TQueue *next;
} TQueue;

//-----------------------HELPERS--------------------------------------------//
void setName(struct TList* p,char* val);

void setDescription(struct TList* p,char* val);

void setBirthD(struct TList* p,char* val);

void setDeathD(struct TList* p,char* val);

void setNext(struct TList *p,struct TList* q);

void setPrev(struct TList* p,struct TList* q);

char* getVal(struct TList* p);

struct TList* getNext(struct TList* p);

bool isEmpty(TList *head);

//-----------------Main Functions----------------------------------------//

TList* getPersonality(FILE *f);

TList* getDatePersonality(FILE *f);

void getInfoByDates(TList *s, TList *DoB);

void getInfoByDates2(TList *s, TList *DoD);

TList* sortWord(TList *syn);

TList* sortWord2(TList *syn);

TList* sortPersonalityTList(TList *syn);

TList* deletepersonality(FILE *f, TList *s, TList *a, char *name);

TList* updatePersonality(FILE *f, TList *s, TList *a,char *name, char *definition,char *DoB, char *DoD);

TList* similarPersonality(TList *s, char *word);

TList* countPersonality(TList *s, char *prt);

TList* palindromeName(TList *s);

TList* mergeNodes(TList *s, TList *a);

TList* merge2Nodes(TList *s, TList *a);

TList* addPersonality(TList *s, TList *a,char *name, char *DoB, char *DoD);

TList* addEvents(TList *b, char *namEvente, char *date);

TQueue* sName(TList *s);

TQueue* ageP(TList *a);

TQueue* toQueue(TList *merged);

#endif
