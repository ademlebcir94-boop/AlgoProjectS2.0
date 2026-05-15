/*
 * LLists_Queues.c
 * Implementation of even-numbered modules for the ALSDS project.
 * Author : student (1st year, NSCS)
 * Year   : 2025-2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "Claude.h"

/* ============================================================
   SECTION 1 – HELPERS / SETTERS / GETTERS
   ============================================================ */

void setName(TList *p, char *val)        { strcpy(p->pname, val); }
void setDescription(TList *p, char *val) { strcpy(p->pdescription, val); }
void setBirthD(TList *p, char *val)      { strcpy(p->pbirthday, val); }
void setDeathD(TList *p, char *val)      { strcpy(p->pdeathday, val); }
void setNext(TList *p, TList *q)         { p->next = q; }
void setPrev(TList *p, TList *q)         { p->prev = q; }
char *getVal(TList *p)                   { return p->pname; }
TList *getNext(TList *p)                 { return p->next; }
bool isEmpty(TList *head)                { return (head == NULL); }

/* ============================================================
   SECTION 2 – LINKED LISTS & QUEUES  (YOUR EVEN MODULES)
   ============================================================ */

/*
 * MODULE 2 – getDatePersonality
 * Reads the text file and builds a singly-linked list where every
 * node stores the personality's full name, birth year and death year.
 * File format:  Name {YYYY-YYYY}=description
 *
 * Bugs fixed from original:
 *  - fclose was inside the while-loop (file closed after first line)
 *  - fopen was called with "rw" – standard C only accepts "r","w","a",
 *    "r+","w+","a+". We use "r" since we only read.
 *  - The file pointer passed by the caller was overwritten but the
 *    caller's variable was not updated; we open internally for safety.
 *  - Missing link between consecutive nodes (prev pointer not set).
 */
TList *getDatePersonality(FILE *f)
{
    char buffer[200];
    char fullname[50], dates[20], birth[10], death[10];
    TList *head = NULL;
    TList *tail = NULL;   /* keep tail to build list in file order */
    TList *temp;

    f = fopen("testfile.txt", "r");
    if (f == NULL) {
        printf("Error: cannot open testfile.txt\n");
        return NULL;
    }

    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        /* Skip comment/separator lines */
        if (buffer[0] == '#' || buffer[0] == '\n') continue;

        /* Parse:  Name {birth-death}=description
           We only need name and dates here. */
        if (sscanf(buffer, "%49[^{]{%19[^}]}", fullname, dates) == 2) {
            /* Trim trailing space from fullname */
            int len = strlen(fullname);
            while (len > 0 && fullname[len - 1] == ' ') {
                fullname[--len] = '\0';
            }

            sscanf(dates, "%9[^-]-%9s", birth, death);

            temp = (TList *)malloc(sizeof(TList));
            if (!temp) { printf("Memory error\n"); break; }

            setName(temp, fullname);
            setBirthD(temp, birth);
            setDeathD(temp, death);
            temp->pdescription[0] = '\0';
            temp->next = NULL;
            temp->prev = NULL;

            /* Append at tail to preserve file order */
            if (head == NULL) {
                head = temp;
                tail = temp;
            } else {
                tail->next = temp;
                temp->prev = tail;
                tail = temp;
            }
        }
    }
    fclose(f);
    return head;
}

/*
 * MODULE 4 – getInfoByDates2
 * Searches the list s for every personality whose death year matches
 * the death year stored in DoD, then prints their info.
 * We compare only the YEAR part (first 4 characters) so "1978" matches
 * even if the stored value includes a month like "1978-12".
 */
void getInfoByDates2(TList *s, TList *DoD)
{
    TList *temp = s;
    bool found = false;

    if (s == NULL) {
        printf("List is Empty!\n");
        return;
    }
    if (DoD == NULL || DoD->pdeathday[0] == '\0') {
        printf("Date is Empty!\n");
        return;
    }

    /* Compare first 4 chars (the year) for flexibility */
    while (temp != NULL) {
        if (strncmp(temp->pdeathday, DoD->pdeathday, 4) == 0) {
            printf("Name       : %s\n", temp->pname);
            printf("Description: %s\n", temp->pdescription);
            printf("Birth Date : %s\n", temp->pbirthday);
            printf("Death Date : %s\n", temp->pdeathday);
            printf("---\n");
            found = true;
        }
        temp = temp->next;
    }
    if (!found) {
        printf("No personality found with death year: %.4s\n",
               DoD->pdeathday);
    }
}

/*
 * MODULE 6 – sortWord2
 * Bubble-sort the list in ASCENDING order by the NUMBER OF CHARACTERS
 * in pname (shortest name first).
 * The swap re-wires the ->next pointers without copying data,
 * which is the correct linked-list approach.
 */
TList *sortWord2(TList *syn)
{
    TList *curr, *nxt, *prev;
    bool swapped;

    if (syn == NULL) {
        printf("List is Empty!\n");
        return NULL;
    }

    do {
        swapped = false;
        prev = NULL;
        curr = syn;

        while (curr->next != NULL) {
            nxt = curr->next;

            if (strlen(curr->pname) > strlen(nxt->pname)) {
                /* Swap nodes */
                if (prev == NULL) {
                    syn = nxt;
                } else {
                    prev->next = nxt;
                }
                curr->next = nxt->next;
                nxt->next  = curr;
                prev       = nxt;
                swapped    = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
    } while (swapped);

    return syn;
}

/*
 * MODULE 8 – deletepersonality
 * Removes a personality by name from:
 *   1. The detailed list   (s  – contains description)
 *   2. The date list       (a  – contains birth/death)
 *   3. The text file       (testfile.txt)
 *
 * Returns the (possibly new) head of the detailed list s.
 *
 * Bugs fixed from original:
 *  - Used a temp file strategy but didn't pass f correctly; now the
 *    function opens the file internally.
 *  - prev pointer for list a was not reset between the two loops.
 */
TList *deletepersonality(FILE *f, TList *s, TList *a, char *name)
{
    TList *temp, *prev;
    char buffer[200];
    bool found;

    if (s == NULL && a == NULL) {
        printf("Both lists are Empty!\n");
        return NULL;
    }

    /* --- Remove from detailed list s --- */
    found = false;
    prev  = NULL;
    temp  = s;
    while (temp != NULL) {
        if (strcmp(temp->pname, name) == 0) {
            found = true;
            if (prev == NULL) {
                s = s->next;
                if (s) s->prev = NULL;
            } else {
                prev->next = temp->next;
                if (temp->next) temp->next->prev = prev;
            }
            free(temp);
            break;
        }
        prev = temp;
        temp = temp->next;
    }
    if (!found) printf("'%s' not found in Detailed List.\n", name);

    /* --- Remove from date list a --- */
    found = false;
    prev  = NULL;
    temp  = a;
    while (temp != NULL) {
        if (strcmp(temp->pname, name) == 0) {
            found = true;
            if (prev == NULL) {
                a = a->next;
                if (a) a->prev = NULL;
            } else {
                prev->next = temp->next;
                if (temp->next) temp->next->prev = prev;
            }
            free(temp);
            break;
        }
        prev = temp;
        temp = temp->next;
    }
    if (!found) printf("'%s' not found in Date List.\n", name);

    /* --- Remove from file --- */
    f = fopen("testfile.txt", "r");
    if (f == NULL) {
        printf("Cannot open testfile.txt for reading.\n");
        return s;
    }
    FILE *tmp = fopen("temp_del.txt", "w");
    if (tmp == NULL) {
        printf("Cannot create temp file.\n");
        fclose(f);
        return s;
    }
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        if (strstr(buffer, name) == NULL)
            fputs(buffer, tmp);
    }
    fclose(f);
    fclose(tmp);
    remove("testfile.txt");
    rename("temp_del.txt", "testfile.txt");

    printf("'%s' deleted successfully.\n", name);
    return s;
}

/*
 * MODULE 10 – similarPersonality
 * Returns a NEW list containing all personalities from s whose birth
 * YEAR or death YEAR matches the birth or death year encoded in word.
 *
 * word format: "YYYY" (a 4-digit year string).
 * We look at the first 4 chars of pbirthday and pdeathday.
 *
 * Example: similarPersonality(list, "1957") returns everyone born
 * or who died in 1957.
 */
TList *similarPersonality(TList *s, char *word)
{
    TList *temp = s;
    TList *result_head = NULL;
    TList *result_tail = NULL;
    TList *newNode;

    if (s == NULL) {
        printf("List is Empty!\n");
        return NULL;
    }
    if (word == NULL || strlen(word) < 4) {
        printf("Invalid year string.\n");
        return NULL;
    }

    while (temp != NULL) {
        /* Match if birth year OR death year equals word (first 4 chars) */
        if (strncmp(temp->pbirthday, word, 4) == 0 ||
            strncmp(temp->pdeathday, word, 4) == 0) {

            newNode = (TList *)malloc(sizeof(TList));
            if (!newNode) { printf("Memory error\n"); break; }

            setName(newNode, temp->pname);
            setDescription(newNode, temp->pdescription);
            setBirthD(newNode, temp->pbirthday);
            setDeathD(newNode, temp->pdeathday);
            newNode->next = NULL;
            newNode->prev = NULL;

            if (result_head == NULL) {
                result_head = newNode;
                result_tail = newNode;
            } else {
                result_tail->next = newNode;
                newNode->prev     = result_tail;
                result_tail       = newNode;
            }
        }
        temp = temp->next;
    }

    if (result_head == NULL)
        printf("No personality found matching year: %.4s\n", word);

    return result_head;
}

/*
 * MODULE 12 – palindromeName
 * Extracts every individual WORD from all pdescription fields in s,
 * checks if it is a palindrome (case-insensitive, letters only),
 * and inserts it in sorted order into a result list.
 *
 * A palindrome here means the word reads the same forwards and
 * backwards ignoring case (e.g., "Aba", "civic", "racecar").
 *
 * Helper: isPalindrome (iterative, case-insensitive, letters only)
 * Helper: inserSorted  (inserts a word keeping list alphabetical)
 */

/* Check if a single clean word is a palindrome (case-insensitive) */
static bool isPalindromeHelper(char *str)
{
    int len = strlen(str);
    char low[100];
    int i;

    /* Build lowercase copy */
    for (i = 0; i < len && i < 99; i++)
        low[i] = tolower((unsigned char)str[i]);
    low[i] = '\0';

    for (i = 0; i < len / 2; i++) {
        if (low[i] != low[len - 1 - i])
            return false;
    }
    return (len > 1); /* single chars excluded – not interesting */
}

/* Insert word into sorted list (alphabetical, no duplicates) */
static TList *insertSortedPalin(TList *head, char *word)
{
    TList *newNode, *temp, *prev;

    /* Avoid duplicates */
    temp = head;
    while (temp != NULL) {
        if (strcmp(temp->pname, word) == 0) return head; /* already in */
        temp = temp->next;
    }

    newNode = (TList *)malloc(sizeof(TList));
    if (!newNode) return head;
    setName(newNode, word);
    newNode->pdescription[0] = '\0';
    newNode->pbirthday[0]    = '\0';
    newNode->pdeathday[0]    = '\0';
    newNode->next = NULL;
    newNode->prev = NULL;

    if (head == NULL || strcmp(word, head->pname) < 0) {
        newNode->next = head;
        if (head) head->prev = newNode;
        return newNode;
    }

    prev = NULL;
    temp = head;
    while (temp != NULL && strcmp(word, temp->pname) > 0) {
        prev = temp;
        temp = temp->next;
    }
    newNode->next = temp;
    newNode->prev = prev;
    prev->next    = newNode;
    if (temp) temp->prev = newNode;
    return head;
}

TList *palindromeName(TList *s)
{
    TList *temp = s;
    TList *result = NULL;
    char buf[200];
    char word[100];
    int i, j;

    if (s == NULL) {
        printf("List is Empty!\n");
        return NULL;
    }

    while (temp != NULL) {
        /* Tokenise the description by spaces / punctuation */
        strncpy(buf, temp->pdescription, 199);
        buf[199] = '\0';

        i = 0;
        while (buf[i] != '\0') {
            /* Skip non-letter characters */
            while (buf[i] != '\0' && !isalpha((unsigned char)buf[i])) i++;
            if (buf[i] == '\0') break;

            /* Collect letters */
            j = 0;
            while (buf[i] != '\0' && isalpha((unsigned char)buf[i])) {
                if (j < 99) word[j++] = buf[i];
                i++;
            }
            word[j] = '\0';

            if (j > 1 && isPalindromeHelper(word))
                result = insertSortedPalin(result, word);
        }

        /* Also check the name itself */
        if (isPalindromeHelper(temp->pname))
            result = insertSortedPalin(result, temp->pname);

        temp = temp->next;
    }

    if (result == NULL)
        printf("No palindrome names found.\n");

    return result;
}

/*
 * MODULE 14 – merge2Nodes
 * Merges the detailed-list s and the date-list a into a CIRCULAR
 * doubly-linked list. Each new node holds all fields from both.
 * We match nodes by pname (same personality must appear in both lists).
 * If a name appears only in s, we still include it with empty dates.
 * The last node's ->next points back to head (circular).
 */
TList *merge2Nodes(TList *s, TList *a)
{
    TList *ts = s;
    TList *ta;
    TList *head   = NULL;
    TList *tail   = NULL;
    TList *newNode;

    if (s == NULL) {
        printf("Detailed list is Empty!\n");
        return NULL;
    }

    while (ts != NULL) {
        newNode = (TList *)malloc(sizeof(TList));
        if (!newNode) { printf("Memory error\n"); break; }

        setName(newNode, ts->pname);
        setDescription(newNode, ts->pdescription);
        /* Default dates from s */
        setBirthD(newNode, ts->pbirthday);
        setDeathD(newNode, ts->pdeathday);
        newNode->next = NULL;
        newNode->prev = NULL;

        /* Try to find matching node in list a to enrich dates */
        ta = a;
        while (ta != NULL) {
            if (strcmp(ta->pname, ts->pname) == 0) {
                setBirthD(newNode, ta->pbirthday);
                setDeathD(newNode, ta->pdeathday);
                break;
            }
            ta = ta->next;
        }

        /* Append to result */
        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next    = newNode;
            newNode->prev = tail;
            tail          = newNode;
        }

        ts = ts->next;
    }

    /* Make it circular: last->next = head, head->prev = last */
    if (head != NULL) {
        tail->next  = head;
        head->prev  = tail;
    }

    return head;
}

/*
 * MODULE 16 – addEvents
 * Adds a new event node to the events list b and also appends it
 * to testfile.txt in the format:
 *   EventName {date}: description_placeholder
 *
 * b     : head of the events linked list
 * namEvente : event name string
 * date  : date string, e.g., "1954-1962"
 */
TList *addEvents(TList *b, char *namEvente, char *date)
{
    TList *newNode;
    TList *temp;
    FILE  *f;
    char   startYear[10], endYear[10];

    if (namEvente == NULL || date == NULL) {
        printf("Invalid event name or date.\n");
        return b;
    }

    /* Build the new node */
    newNode = (TList *)malloc(sizeof(TList));
    if (!newNode) { printf("Memory error\n"); return b; }

    setName(newNode, namEvente);
    setDescription(newNode, "");   /* description added later if needed */

    /* Split date "YYYY-YYYY" into birth (start) and death (end) */
    if (sscanf(date, "%9[^-]-%9s", startYear, endYear) == 2) {
        setBirthD(newNode, startYear);
        setDeathD(newNode, endYear);
    } else {
        setBirthD(newNode, date);
        setDeathD(newNode, "");
    }
    newNode->next = NULL;
    newNode->prev = NULL;

    /* Append at tail of b */
    if (b == NULL) {
        b = newNode;
    } else {
        temp = b;
        while (temp->next != NULL) temp = temp->next;
        temp->next    = newNode;
        newNode->prev = temp;
    }

    /* Write to file */
    f = fopen("testfile.txt", "a");
    if (f == NULL) {
        printf("Cannot open testfile.txt for writing.\n");
        return b;
    }
    fprintf(f, "%s {%s}: \n", namEvente, date);
    fclose(f);

    printf("Event '%s' added successfully.\n", namEvente);
    return b;
}

/* ============================================================
   QUEUE HELPERS
   ============================================================ */

/* Create a new TQueue node wrapping a TList node */
static TQueue *newQueueNode(TList *data)
{
    TQueue *q = (TQueue *)malloc(sizeof(TQueue));
    if (!q) return NULL;
    q->data = data;
    q->next = NULL;
    return q;
}

/* Enqueue at tail */
static TQueue *enqueue(TQueue *head, TList *data)
{
    TQueue *node = newQueueNode(data);
    TQueue *temp;
    if (!node) return head;
    if (head == NULL) return node;
    temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = node;
    return head;
}

/*
 * MODULE 18 – ageP
 * Sorts all personalities by AGE (death_year - birth_year) in
 * ascending order and returns them as a queue (youngest first).
 *
 * Strategy:
 *   1. Copy pointers to a local array.
 *   2. Insertion-sort by age.
 *   3. Build the queue from sorted array.
 *
 * Age is calculated from the first 4 characters of pbirthday/pdeathday.
 */
TQueue *ageP(TList *a)
{
    /* Count nodes */
    TList  *temp = a;
    int     count = 0;
    TList **arr;
    int     i, j, age_i;
    TList  *key;
    TQueue *result = NULL;

    if (a == NULL) {
        printf("List is Empty!\n");
        return NULL;
    }

    while (temp != NULL) { count++; temp = temp->next; }

    arr = (TList **)malloc(count * sizeof(TList *));
    if (!arr) { printf("Memory error\n"); return NULL; }

    temp = a;
    for (i = 0; i < count; i++) { arr[i] = temp; temp = temp->next; }

    /* Compute age inline: death_year - birth_year */
#define AGE(node) (atoi((node)->pdeathday) - atoi((node)->pbirthday))

    /* Insertion sort by age ascending */
    for (i = 1; i < count; i++) {
        key   = arr[i];
        age_i = AGE(key);
        j     = i - 1;
        while (j >= 0 && AGE(arr[j]) > age_i) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
#undef AGE

    /* Build queue from sorted array */
    for (i = 0; i < count; i++)
        result = enqueue(result, arr[i]);

    free(arr);
    return result;
}

/* ============================================================
   SECTION 3 – STACKS  (YOUR EVEN MODULES)
   ============================================================ */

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


/*
 * MODULE 2 (Stack) – getInfoPersonality
 * Searches the stack for a personality by name and prints all its info.
 * Returns a pointer to the found node (or NULL if not found).
 * The stack is NOT modified.
 */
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

/*
 * MODULE 4 (Stack) – deleteName
 * Deletes the first node whose pname matches 'name' from the stack.
 * Returns the (possibly new) top of stack.
 */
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

/*
 * MODULE 6 (Stack) – stackToQueue
 * Converts a stack to a sorted queue.
 * We collect all nodes, sort alphabetically by name, then enqueue.
 *
 * We use a simple selection sort on a pointer array because the data
 * set is small (historical personalities).
 */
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

/*
 * MODULE 8 (Stack) – addNameStack
 * Inserts a new personality into the stack in SORTED (alphabetical)
 * order so the stack stays sorted from top (smallest) to bottom.
 *
 * Strategy: pop everything smaller than the new name into a temp stack,
 * push the new name, then restore the popped nodes.
 */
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

/*
 * MODULE 10 (Stack) – continuousSearch (pronunciationStack)
 * Prints all PAIRS of events in the stack whose date ranges overlap.
 * Two events [b1,d1] and [b2,d2] overlap when b1<=d2 AND b2<=d1.
 * We use the birth year as start and death year as end.
 */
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

/*
 * MODULE 14 (Stack) – recRevStack
 * Reverses a stack using RECURSION (no extra data structure allowed).
 *
 * Approach:
 *   1. Recursively reverse the rest of the stack.
 *   2. Insert the current top at the BOTTOM of the reversed stack
 *      (using a helper that also uses recursion).
 */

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

/* ============================================================
   SECTION 5 – RECURSION  (YOUR EVEN MODULES)
   ============================================================ */

/*
 * MODULE 2 (Recursion) – removeOccurence
 * Removes ALL lines containing 'word' from the file using recursion.
 *
 * Strategy: read one line at a time recursively; only write lines
 * that do NOT contain word.
 *
 * We use an intermediate static FILE pointer for the output file so
 * we do not need to pass it through every recursive call.
 */
static FILE *recOutFile = NULL;  /* output file for removeOccurence */

static void removeOccurenceRec(FILE *f, char *word)
{
    char buffer[200];
    /* Base case: end of file */
    if (fgets(buffer, sizeof(buffer), f) == NULL) return;

    /* Write line only if word not found in it */
    if (strstr(buffer, word) == NULL)
        fputs(buffer, recOutFile);

    /* Recurse for the rest of the file */
    removeOccurenceRec(f, word);
}

void removeOccurence(FILE *f, char *word)
{
    if (word == NULL) return;

    f = fopen("testfile.txt", "r");
    if (f == NULL) { printf("Cannot open testfile.txt\n"); return; }

    recOutFile = fopen("temp_rem.txt", "w");
    if (recOutFile == NULL) {
        printf("Cannot create temp file\n");
        fclose(f);
        return;
    }

    removeOccurenceRec(f, word);

    fclose(f);
    fclose(recOutFile);
    recOutFile = NULL;

    remove("testfile.txt");
    rename("temp_rem.txt", "testfile.txt");
    printf("All occurrences of '%s' removed from file.\n", word);
}

/*
 * MODULE 4 (Recursion) – namePermutation
 * Prints ALL permutations of the characters in 'name' using recursion.
 * Classic backtracking approach: swap, recurse, swap back.
 *
 * For a name like "Ali" it prints: Ali, Ail, lAi, liA, iAl, ilA
 */
static void permHelper(char *name, int start, int len)
{
    int i;
    char tmp;
    if (start == len - 1) {
        printf("%s\n", name);
        return;
    }
    for (i = start; i < len; i++) {
        /* Swap name[start] and name[i] */
        tmp        = name[start];
        name[start]= name[i];
        name[i]    = tmp;

        permHelper(name, start + 1, len);

        /* Swap back (backtrack) */
        tmp        = name[start];
        name[start]= name[i];
        name[i]    = tmp;
    }
}

void namePermutation(char *name)
{
    if (name == NULL || strlen(name) == 0) {
        printf("Empty name.\n");
        return;
    }
    char copy[100];
    strncpy(copy, name, 99);
    copy[99] = '\0';
    printf("Permutations of '%s':\n", name);
    permHelper(copy, 0, strlen(copy));
}

/*
 * MODULE 6 (Recursion) – longestSubyear
 * Prints all events from 'events' list whose date range OVERLAPS
 * with [date1, date2] using RECURSION.
 *
 * Overlap condition: event_start <= date2_year AND date1_year <= event_end
 */
static void longestSubyearRec(TList *node, int y1, int y2)
{
    int b, d;
    if (node == NULL) return;

    b = atoi(node->pbirthday);
    d = atoi(node->pdeathday);

    if (b != 0 && d != 0 && b <= y2 && y1 <= d) {
        printf("  %s {%s-%s}\n",
               node->pname, node->pbirthday, node->pdeathday);
    }
    longestSubyearRec(node->next, y1, y2);
}

void longestSubyear(char *date1, char *date2, TList *events)
{
    int y1 = atoi(date1);
    int y2 = atoi(date2);

    if (y1 == 0 || y2 == 0) {
        printf("Invalid date format. Use 4-digit years.\n");
        return;
    }
    if (events == NULL) {
        printf("Events list is Empty!\n");
        return;
    }
    printf("Events overlapping [%s - %s]:\n", date1, date2);
    longestSubyearRec(events, y1, y2);
}

/*
 * MODULE 8 (Recursion) – isPalindromeWord
 * Checks recursively if a string reads the same forwards and backwards.
 * Case-insensitive comparison on letters only.
 *
 * We advance two indices: lo from left, hi from right,
 * skipping non-letter characters.
 */
static bool isPalinRec(char *s, int lo, int hi)
{
    /* Move lo to the next letter */
    while (lo < hi && !isalpha((unsigned char)s[lo])) lo++;
    /* Move hi to the previous letter */
    while (lo < hi && !isalpha((unsigned char)s[hi])) hi--;

    if (lo >= hi) return true;  /* base case: crossed or met */

    if (tolower((unsigned char)s[lo]) != tolower((unsigned char)s[hi]))
        return false;

    return isPalinRec(s, lo + 1, hi - 1);
}

bool isPalindromeWord(char *event)
{
    if (event == NULL || strlen(event) == 0) return false;
    return isPalinRec(event, 0, (int)strlen(event) - 1);
}

/* ============================================================
   END OF FILE
   ============================================================ */
