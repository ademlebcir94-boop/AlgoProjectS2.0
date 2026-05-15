#ifndef CLAUDE_H
#define CLAUDE_H

#include <stdio.h>
#include <stdbool.h>

/* ============================================================
   NODE STRUCTURES
   ============================================================ */

/* Doubly-linked list node – holds one personality or event */
typedef struct TList {
    char pname[50];
    char pdescription[200];
    char pbirthday[20];
    char pdeathday[20];
    struct TList *next;
    struct TList *prev;
} TList;

/* Queue node */
typedef struct TQueue {
    TList *data;
    struct TQueue *next;
} TQueue;

/* Stack node */
typedef struct TStack {
    char pname[50];
    char pdescription[200];
    char pbirthday[20];
    char pdeathday[20];
    struct TStack *next;
} TStack;

/* ============================================================
   HELPERS
   ============================================================ */
void   setName       (TList *p, char *val);
void   setDescription(TList *p, char *val);
void   setBirthD     (TList *p, char *val);
void   setDeathD     (TList *p, char *val);
void   setNext       (TList *p, TList *q);
void   setPrev       (TList *p, TList *q);
char  *getVal        (TList *p);
TList *getNext       (TList *p);
bool   isEmpty       (TList *head);

/* ============================================================
   SECTION 2 – LINKED LISTS & QUEUES  (YOUR even functions)
   ============================================================ */
TList  *getDatePersonality (FILE *f);
void    getInfoByDates2    (TList *s, TList *DoD);
TList  *sortWord2          (TList *syn);
TList  *deletepersonality  (FILE *f, TList *s, TList *a, char *name);
TList  *similarPersonality (TList *s, char *word);
TList  *palindromeName     (TList *s);
TList  *merge2Nodes        (TList *s, TList *a);
TList  *addEvents          (TList *b, char *namEvente, char *date);
TQueue *ageP               (TList *a);

/* teammate odd functions – declared so linker is happy */
TList  *getPersonality     (FILE *f);
void    getInfoByDates     (TList *s, TList *DoB);
TList  *sortWord           (TList *syn);
TList  *sortPersonality    (TList *syn);
TList  *updatePersonality  (FILE *f, TList *s, TList *a,
                            char *name, char *definition,
                            char *DoB, char *DoD);
TList  *countPersonality   (TList *s, char *prt);
TList  *mergeNodes         (TList *s, TList *a);
TList  *addPersonality     (TList *s, TList *a,
                            char *name, char *DoB, char *DoD);
TQueue *sName              (TList *s);
TQueue *toQueue            (TList *merged);

/* ============================================================
   SECTION 3 – STACKS  (YOUR even functions)
   ============================================================ */
TStack *getInfoPersonality (TStack *stk, char *name);
TStack *deleteName         (TStack *stk, char *name);
TQueue *stackToQueue       (TStack *stk);
TStack *addNameStack       (TStack *stk, char *name,
                            char *definition,
                            char *DoB, char *DoD);
void    continuousSearch   (TStack *stk);
TStack *recRevStack        (TStack *stk);

/* teammate odd stack functions */
TStack *toStack        (TList *merged);
TStack *sortNameStack  (TStack *s);
TStack *updateStack    (TStack *stk, char *name, char *def,
                        char *DoB, char *DoD);
TList  *stackToList    (TStack *stk);
TStack *definitionStack(TStack *stk);
char   *getSmallest    (TStack *stk);
bool    isPersonalityKilled(char *word);
TStack *recRevStack_odd(TStack *stk);

/* ============================================================
   SECTION 5 – RECURSION  (YOUR even functions)
   ============================================================ */
void removeOccurence (FILE *f, char *word);
void namePermutation (char *name);
void longestSubyear  (char *date1, char *date2, TList *events);
bool isPalindromeWord(char *event);

/* teammate odd recursion functions */
int  countOccurence    (FILE *f, char *name);
void replaceOccurence  (FILE *f, char *name, char *DoB, char *DoD);
void subseqName        (char *word);
int  distinctSubseqWord(char *event);

#endif
