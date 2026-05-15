#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "Stacks.h"



/* --- Stack push / pop helpers --- */
static TStack *push(TStack *top, char *name, char *desc,
                    char *dob, char *dod)
{
    TStack *node = (TStack *)malloc(sizeof(TStack));
    if (!node) return top;
    strncpy(node->pname,        name, 49);  node->pname[49]        = '\0';
    strncpy(node->pdescription, desc, 199); node->pdescription[199]= '\0';
    strncpy(node->pbirthday,    dob,  19);  node->pbirthday[19]    = '\0';
    strncpy(node->pdeathday,    dod,  19);  node->pdeathday[19]    = '\0';
    node->next = top;
    return node;
}


TStack *toStack(TList *merged)
{
    TList  *temp = merged;
    TStack *stk  = NULL;
 
    if (!merged) { printf("Merged list is Empty!\n"); return NULL; }
 
    do {
        stk  = tm_push(stk, temp->pname, temp->pdescription,
                       temp->pbirthday,  temp->pdeathday);
        temp = temp->next;
    } while (temp && temp != merged);
 
    return stk;
}





TStack *getInfoPersonality(TStack *stk, char *name)
{
    TStack *temp = stk;

    if (stk == NULL) {
        printf("Stack is Empty!\n");
        return NULL;
    }

    while (temp != NULL) {
        if (strcmp(temp->pname, name) == 0) {
            printf("Name       : %s\n", temp->pname);
            printf("Description: %s\n", temp->pdescription);
            printf("Birth Date : %s\n", temp->pbirthday);
            printf("Death Date : %s\n", temp->pdeathday);
            return temp;
        }
        temp = temp->next;
    }
    printf("Personality '%s' not found in stack.\n", name);
    return NULL;
}


TStack *sortNameStack(TStack *s)
{
    TStack *temp = s;
    int     count = 0, i, j, minIdx;
    TStack **arr, *newTop = NULL;
 
    if (!s) { printf("Stack is Empty!\n"); return NULL; }
 
    while (temp) { count++; temp = temp->next; }
    arr = (TStack **)malloc(count * sizeof(TStack *));
    if (!arr) { printf("Memory error\n"); return s; }
 
    temp = s;
    for (i = 0; i < count; i++) { arr[i] = temp; temp = temp->next; }
 
    /* Selection sort A-Z */
    for (i = 0; i < count - 1; i++) {
        minIdx = i;
        for (j = i+1; j < count; j++)
            if (strcmp(arr[j]->pname, arr[minIdx]->pname) < 0)
                minIdx = j;
        if (minIdx != i) {
            TStack *sw = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = sw;
        }
    }
 
    /* Rebuild – push in reverse so smallest ends on top */
    for (i = count - 1; i >= 0; i--)
        newTop = tm_push(newTop, arr[i]->pname, arr[i]->pdescription,
                         arr[i]->pbirthday, arr[i]->pdeathday);
 
    /* Free old stack nodes */
    while (s) { TStack *old = s; s = s->next; free(old); }
    free(arr);
    return newTop;
}


TStack *deleteName(TStack *stk, char *name)
{
    TStack *temp = stk;
    TStack *prev = NULL;
    bool found   = false;

    if (stk == NULL) {
        printf("Stack is Empty!\n");
        return NULL;
    }

    while (temp != NULL) {
        if (strcmp(temp->pname, name) == 0) {
            found = true;
            if (prev == NULL) {
                stk = stk->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            printf("'%s' deleted from stack.\n", name);
            break;
        }
        prev = temp;
        temp = temp->next;
    }
    if (!found) printf("'%s' not found in stack.\n", name);
    return stk;
}


TStack *updateStack(TStack *stk, char *name, char *def,
                    char *DoB, char *DoD)
{
    TStack *temp = stk;
    bool    found = false;
 
    if (!stk) { printf("Stack is Empty!\n"); return NULL; }
 
    while (temp) {
        if (strcmp(temp->pname, name) == 0) {
            if (def && def[0]) strncpy(temp->pdescription, def, 199);
            if (DoB && DoB[0]) strncpy(temp->pbirthday,    DoB, 19);
            if (DoD && DoD[0]) strncpy(temp->pdeathday,    DoD, 19);
            printf("'%s' updated in stack.\n", name);
            found = true;
            break;
        }
        temp = temp->next;
    }
    if (!found) printf("'%s' not found in stack.\n", name);
    return stk;
}


TQueue *stackToQueue(TStack *stk)
{
    TStack *temp = stk;
    int     count = 0, i, j;
    TStack **arr;
    int      minIdx;
    TQueue  *result = NULL;
    TList   *proxy;   /* we wrap each stack node in a temporary TList */

    if (stk == NULL) {
        printf("Stack is Empty!\n");
        return NULL;
    }

    while (temp != NULL) { count++; temp = temp->next; }

    arr = (TStack **)malloc(count * sizeof(TStack *));
    if (!arr) { printf("Memory error\n"); return NULL; }

    temp = stk;
    for (i = 0; i < count; i++) { arr[i] = temp; temp = temp->next; }

    /* Selection sort alphabetically */
    for (i = 0; i < count - 1; i++) {
        minIdx = i;
        for (j = i + 1; j < count; j++) {
            if (strcmp(arr[j]->pname, arr[minIdx]->pname) < 0)
                minIdx = j;
        }
        if (minIdx != i) {
            TStack *swap = arr[i];
            arr[i]       = arr[minIdx];
            arr[minIdx]  = swap;
        }
    }

    /* Build queue – create proxy TList nodes so TQueue can hold data */
    for (i = 0; i < count; i++) {
        proxy = (TList *)malloc(sizeof(TList));
        if (!proxy) break;
        strncpy(proxy->pname,        arr[i]->pname,        49);
        strncpy(proxy->pdescription, arr[i]->pdescription, 199);
        strncpy(proxy->pbirthday,    arr[i]->pbirthday,    19);
        strncpy(proxy->pdeathday,    arr[i]->pdeathday,    19);
        proxy->next = NULL;
        proxy->prev = NULL;
        result = enqueue(result, proxy);
    }

    free(arr);
    return result;
}


TList *stackToList(TStack *stk)
{
    TStack *temp = stk;
    int     count = 0, i, j, minIdx;
    TStack **arr;
    TList  *head = NULL, *tail = NULL, *newNode;
 
    if (!stk) { printf("Stack is Empty!\n"); return NULL; }
 
    while (temp) { count++; temp = temp->next; }
    arr = (TStack **)malloc(count * sizeof(TStack *));
    if (!arr) { printf("Memory error\n"); return NULL; }
 
    temp = stk;
    for (i = 0; i < count; i++) { arr[i] = temp; temp = temp->next; }
 
    /* Selection sort alphabetically */
    for (i = 0; i < count - 1; i++) {
        minIdx = i;
        for (j = i+1; j < count; j++)
            if (strcmp(arr[j]->pname, arr[minIdx]->pname) < 0)
                minIdx = j;
        if (minIdx != i) {
            TStack *sw = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = sw;
        }
    }
 
    for (i = 0; i < count; i++) {
        newNode = (TList *)malloc(sizeof(TList));
        if (!newNode) break;
        setName(newNode, arr[i]->pname);
        setDescription(newNode, arr[i]->pdescription);
        setBirthD(newNode, arr[i]->pbirthday);
        setDeathD(newNode, arr[i]->pdeathday);
        newNode->next = newNode->prev = NULL;
 
        if (!head) { head = tail = newNode; }
        else { tail->next = newNode; newNode->prev = tail; tail = newNode; }
    }
 
    free(arr);
    return head;
}


TStack *addNameStack(TStack *stk, char *name, char *definition,
                     char *DoB, char *DoD)
{
    TStack *temp   = NULL;  /* holds nodes popped temporarily */
    TStack *newTop = stk;

    /* Pop all nodes whose name comes BEFORE 'name' alphabetically */
    while (newTop != NULL && strcmp(newTop->pname, name) < 0) {
        TStack *node = newTop;
        newTop = newTop->next;
        node->next = temp;
        temp = node;
    }

    /* Push the new node */
    newTop = push(newTop, name, definition, DoB, DoD);

    /* Push back the temporarily removed nodes */
    while (temp != NULL) {
        TStack *node = temp;
        temp = temp->next;
        node->next = newTop;
        newTop = node;
    }

    return newTop;
}


TStack *definitionStack(TStack *stk)
{
    TStack *temp = stk;
    int     count = 0, i, j;
    TStack **arr;
    TStack  *newTop = NULL;
 
    if (!stk) { printf("Stack is Empty!\n"); return NULL; }
 
    while (temp) { count++; temp = temp->next; }
    arr = (TStack **)malloc(count * sizeof(TStack *));
    if (!arr) { printf("Memory error\n"); return stk; }
 
    temp = stk;
    for (i = 0; i < count; i++) { arr[i] = temp; temp = temp->next; }
 
    /* Word count helper */
 
    /* Insertion sort ascending by word count */
    for (i = 1; i < count; i++) {
        TStack *key = arr[i];
        int     kw  = wordCount(arr[i]->pdescription);
        j = i - 1;
        while (j >= 0 && wordCount(arr[j]->pdescription) > kw) { arr[j+1]=arr[j]; j--; }
        arr[j+1] = key;
    }
 
    /* Rebuild – push in reverse so shortest ends on top */
    for (i = count - 1; i >= 0; i--)
        newTop = tm_push(newTop, arr[i]->pname, arr[i]->pdescription,
                         arr[i]->pbirthday, arr[i]->pdeathday);
 
    while (stk) { TStack *old = stk; stk = stk->next; free(old); }
    free(arr);
    return newTop;
}


static int countWords(const char *s)
{
    int count = 0;
    int inWord = 0;
    while (*s) {
        if (*s == ' ' || *s == '\t' || *s == '\n') {
            inWord = 0;
        } else {
            if (!inWord) { count++; inWord = 1; }
        }
        s++;
    }
    return count;
}


char *getSmallest(TStack *stk)
{
    TStack *temp = stk;
    TStack *best = NULL;
 
    if (!stk) { printf("Stack is Empty!\n"); return NULL; }
 
    while (temp) {
        if (!best || strlen(temp->pdescription) < strlen(best->pdescription))
            best = temp;
        temp = temp->next;
    }
    printf("Smallest definition: [%s] → \"%s\"\n",
           best->pname, best->pdescription);
    return best->pname;
}

 
TStack *pronunciationStack(TStack *stk, TStack **longStk)
{
    TStack *temp    = stk;
    TStack *shortSt = NULL;
    int     words;
 
    if (stk == NULL) {
        printf("Stack is Empty!\n");
        return NULL;
    }
    *longStk = NULL;
 
    while (temp != NULL) {
        words = countWords(temp->pdescription);
        if (words <= 5) {
            shortSt = push(shortSt, temp->pname, temp->pdescription,
                           temp->pbirthday, temp->pdeathday);
        } else {
            *longStk = push(*longStk, temp->pname, temp->pdescription,
                            temp->pbirthday, temp->pdeathday);
        }
        temp = temp->next;
    }
    return shortSt;
}



bool isPersonalityKilled(char *word)
{
    FILE *f;
    char  buffer[300];
    bool  found = false;
 
    if (!word) return false;
 
    f = fopen("testfile.txt", "r");
    if (!f) { printf("Cannot open file.\n"); return false; }
 
    while (fgets(buffer, sizeof(buffer), f)) {
        if (strstr(buffer, word)) {
            /* Convert buffer to lowercase for keyword search */
            char lower[300];
            int  i;
            for (i = 0; buffer[i] && i < 299; i++)
                lower[i] = tolower((unsigned char)buffer[i]);
            lower[i] = '\0';
 
            if (strstr(lower, "killed")       ||
                strstr(lower, "assassinated") ||
                strstr(lower, "executed")     ||
                strstr(lower, "martyr")) {
                printf("'%s' was killed/assassinated according to records.\n", word);
                found = true;
            } else {
                printf("'%s' was NOT recorded as killed.\n", word);
            }
            fclose(f);
            return found;
        }
    }
    fclose(f);
    printf("'%s' not found in file.\n", word);
    return false;
}


void continuousSearch(TStack *stk)
{
    TStack *i, *j;
    int b1, d1, b2, d2;
    bool found = false;

    if (stk == NULL) {
        printf("Stack is Empty!\n");
        return;
    }

    printf("Overlapping events:\n");
    for (i = stk; i != NULL; i = i->next) {
        b1 = atoi(i->pbirthday);
        d1 = atoi(i->pdeathday);
        if (b1 == 0 || d1 == 0) continue; /* skip if no valid years */

        for (j = i->next; j != NULL; j = j->next) {
            b2 = atoi(j->pbirthday);
            d2 = atoi(j->pdeathday);
            if (b2 == 0 || d2 == 0) continue;

            /* Overlap check */
            if (b1 <= d2 && b2 <= d1) {
                printf("  [%s {%d-%d}]  overlaps with  [%s {%d-%d}]\n",
                       i->pname, b1, d1, j->pname, b2, d2);
                found = true;
            }
        }
    }
    if (!found) printf("  No overlapping events found.\n");
}



/* Helper: insert node at the very bottom of a stack */
static TStack *insertAtBottom(TStack *top, TStack *node)
{
    if (top == NULL) {
        node->next = NULL;
        return node;
    }
    top->next = insertAtBottom(top->next, node);
    return top;
}



TStack *recRevStack(TStack *stk)
{
    TStack *top;
    if (stk == NULL || stk->next == NULL)
        return stk;

    top       = stk;
    stk       = recRevStack(stk->next);
    top->next = NULL;
    stk       = insertAtBottom(stk, top);
    return stk;
}


