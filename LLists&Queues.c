#include <stdio.h>
#include "LLists&Queues.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>



//-------------------------Helpers-----------------------------------------//



//-----------Linked Lists-------------------//

void setName(struct TList* p, char* val)
{
    strcpy(p->pname,val);
}


void setDescription(struct TList* p, char* val)
{
    strcpy(p->pdescription,val);
}


void setBirthD(struct TList* p, char* val)
{
    strcpy(p->pbirthday,val);
}


void setDeathD(struct TList* p, char* val)
{
    strcpy(p->pdeathday,val);
}

void setNext(struct TList* p,struct TList* q)
{
    p->next=q;
}

void setPrev(struct TList *p,struct TList *q)
{
    p->prev=q;
}

char *getVal(TList *p)
{ 
    return p->pname; 
}

TList *getNext(TList *p)
{ 
    return p->next; 
}

bool isEmpty(TList* head)
{
    return(head == NULL);
}


//----------------------Queues-------------------//

static TQueue *newQueueNode(TList *data)
{
    TQueue *q = (TQueue *)malloc(sizeof(TQueue));
    if (!q) return NULL;
    q->data = data;
    q->next = NULL;
    return q;
}
 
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

//----------------------------------------------------------------------------------------------------//







//--------------------------Main Functions---------------------------------------------------------------//

TList* getPersonality(FILE *f)
{
    char  buffer[300];
    char  fullname[50], dates[25], desc[200];
    TList *head = NULL, *tail = NULL, *temp;
 
    f = fopen("testfile.txt", "r");
    if (!f) { printf("Error: cannot open testfile.txt\n"); return NULL; }
 
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        /* Normalise line endings */
        int blen = strlen(buffer);
        while (blen > 0 && (buffer[blen-1] == '\n' || buffer[blen-1] == '\r'))
            buffer[--blen] = '\0';
 
        if (buffer[0] == '#' || buffer[0] == '\0') continue;
 
        desc[0] = '\0';
        if (sscanf(buffer, "%49[^{]{%24[^}]}=%199[^\n]",
                   fullname, dates, desc) >= 2) {
 
            /* Trim trailing whitespace from name */
            int len = strlen(fullname);
            while (len > 0 && (unsigned char)fullname[len-1] <= ' ')
                fullname[--len] = '\0';
 
            /* Trim desc */
            len = strlen(desc);
            while (len > 0 && (unsigned char)desc[len-1] <= ' ')
                desc[--len] = '\0';
 
            temp = (TList *)malloc(sizeof(TList));
            if (!temp) break;
 
            setName(temp, fullname);
            setDescription(temp, desc);
            temp->pbirthday[0] = '\0';
            temp->pdeathday[0] = '\0';
            temp->next = NULL;
            temp->prev = NULL;
 
            if (!head) { head = tail = temp; }
            else { tail->next = temp; temp->prev = tail; tail = temp; }
        }
    }
    fclose(f);
    return head;
}



TList* getDatePersonality(FILE *f)
{
char buffer[100];    
char fullname[50],dates[20],birth[10],death[10];
struct TList* head=NULL;
struct TList* temp;
f=fopen("testfile.txt","rw");
if(f==NULL)
{
    printf("File is Empty!!\n");
    return NULL;
}
while(fgets(buffer,sizeof(buffer),f)!= NULL)
{
  if(sscanf(buffer,"%[^{]{%[^}]}",fullname,dates)==2)
{
    sscanf(dates,"%[^-]-%s",birth,death);
    temp=(TList*)malloc(sizeof(TList));
    setName(temp,fullname);
    setBirthD(temp,birth);
    setDeathD(temp,death);
    setNext(temp,head);
    setPrev(temp,NULL);
    head=temp;
}
}
 fclose(f);
 return head;
}   



void getInfoByDates(TList *s, TList *DoB)
{
    TList *temp = s;
    bool   found = false;
 
    if (!s)   { printf("List is Empty!\n"); return; }
    if (!DoB || DoB->pbirthday[0] == '\0') {
        printf("Date is Empty!\n"); return;
    }
 
    while (temp) {
        if (strncmp(temp->pbirthday, DoB->pbirthday, 4) == 0) {
            printf("Name       : %s\n", temp->pname);
            printf("Description: %s\n", temp->pdescription);
            printf("Birth Date : %s\n", temp->pbirthday);
            printf("Death Date : %s\n", temp->pdeathday);
            printf("---\n");
            found = true;
        }
        temp = temp->next;
    }
    if (!found)
        printf("No personality found with birth year: %.4s\n", DoB->pbirthday);

}



    
void getInfoByDates2(TList *s, TList *DoD)
{
    struct TList* temp=s;
    bool found=false;
    if(s==NULL)
    {
        printf("List is Empty!!\n");
        return;
    }
    if(isEmpty(DoD))
    {
        printf("Date is Empty!!\n");
        return;
    }
    else
    {
        while(temp!=NULL)
        {
            if(strcmp(temp->pdeathday,DoD->pdeathday)==0)
            {
                printf("Name: %s\n",temp->pname);
                printf("Description: %s\n",temp->pdescription);
                printf("Birth Date: %s\n",temp->pbirthday);
                found=true;
            }
            temp=temp->next;
        }
        if(!found)
        {
            printf("No personality found with this death date!\n");
        }
    }
}


TList *sortWord(TList *syn)
{
     TList *curr, *nxt, *prev;
    bool   swapped;
 
    if (!syn) { printf("List is Empty!\n"); return NULL; }
 
    do {
        swapped = false;
        prev = NULL;
        curr = syn;
 
        while (curr->next) {
            nxt = curr->next;
            if (strcmp(curr->pname, nxt->pname) > 0) {
                if (!prev) syn = nxt;
                else       prev->next = nxt;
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


TList* sortWord2(TList *syn)
{
    struct TList *curr,*next,*prev;
    bool swapped;
    if(syn==NULL)
    {
        printf("List is Empty!!\n");
        return NULL;
    }
    do
    {
        swapped=false;
        prev =NULL;
        curr=syn;
        while(curr->next!=NULL)
        {
            next=curr->next;
            if(strlen(curr->pname)>strlen(next->pname))
            {
                if(prev==NULL)
                {
                    syn=next;
                    curr->next=next->next;
                    next->next=curr;
                    prev=next;
                    swapped=true;
                }
                else{
                prev->next=next;
                curr->next=next->next;
                next->next=curr;
                prev=next;
                swapped=true;
                }
            }
            else{
                prev=curr;
                curr=curr->next;
            }
        }
        }while(swapped==true);
        return syn;
    }


TList *sortPersonality(TList *syn)
{ 
    TList *temp = syn;
    int    count = 0, i, j;
    TList **arr;
    TList  *key;
 
    if (!syn) { printf("List is Empty!\n"); return NULL; }
 
    while (temp) { count++; temp = temp->next; }
    arr = (TList **)malloc(count * sizeof(TList *));
    if (!arr) { printf("Memory error\n"); return syn; }
 
    temp = syn;
    for (i = 0; i < count; i++) { arr[i] = temp; temp = temp->next; }
 
#define PAGE(n) (atoi((n)->pdeathday) - atoi((n)->pbirthday))
 
    for (i = 1; i < count; i++) {
        key = arr[i];
        j   = i - 1;
        while (j >= 0 && PAGE(arr[j]) > PAGE(key)) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
#undef PAGE
 
    /* Re-link the list */
    for (i = 0; i < count - 1; i++) {
        arr[i]->next = arr[i+1];
        arr[i+1]->prev = arr[i];
    }
    arr[0]->prev         = NULL;
    arr[count-1]->next   = NULL;
 
    TList *result = arr[0];
    free(arr);
    return result;

}


TList* deletepersonality(FILE *f, TList *s, TList *a, char *name)
    {
        struct TList* temp1=s;
        struct TList* temp2=a;
        struct TList* prev=NULL;
        char buffer[100];
        bool found;
        if(s==NULL || a==NULL)
        {
            printf("Lists are Empty!!\n");
            return NULL;
        }
        found=false;
        while(temp1!=NULL)
        {
            if(strcmp(temp1->pname,name)==0)
            {
                found=true;
                if(temp1==s)
                {
                    s=s->next;
                    free(temp1);
                    temp1=NULL;
                    break;
                }
                else{
                    prev->next=temp1->next;
                    free(temp1);
                    temp1=NULL;
                    break;
                }

            }
            else{
                prev=temp1;
                temp1=temp1->next;
            }
        }
        if(!found)
        {
            printf("Personality not found in Detailed List!!\n");
        }
        prev=NULL;
        found=false;

        while(temp2!=NULL)
        {
            if(strcmp(temp2->pname,name)==0)
            {
                found=true;
                if(temp2==a)
                {
                    a=a->next;
                    free(temp2);
                    temp2=NULL;
                    break;
                }
                else{
                    prev->next=temp2->next;
                    free(temp2);
                    temp2=NULL;
                    break;
                }

            }
            else{
                prev=temp2;
                temp2=temp2->next;
            }
        }
        if(!found)
        {
            printf("Personality not found in Summarized List !!\n");
        }
        FILE *temp = fopen("temp.txt", "w");
        rewind(f); // go back to beginning of file!
        while(fgets(buffer, sizeof(buffer), f) != NULL)
        {
         if(strstr(buffer, name) == NULL)
         fputs(buffer, temp);
        }
        fclose(temp);
        fclose(f);
        remove("testfile.txt");
        rename("temp.txt", "testfile.txt");
        return(s);
    }


TList *updatePersonality(FILE *f, TList *s, TList *a,char *name, char *definition,char *DoB, char *DoD)
{
    TList *temp;
    char   buffer[300];
    bool   found = false;
 
    /* Update detailed list */
    temp = s;
    while (temp) {
        if (strcmp(temp->pname, name) == 0) {
            if (definition && definition[0]) setDescription(temp, definition);
            if (DoB && DoB[0])              setBirthD(temp, DoB);
            if (DoD && DoD[0])              setDeathD(temp, DoD);
            found = true;
            break;
        }
        temp = temp->next;
    }
    if (!found) { printf("'%s' not found in detailed list.\n", name); return s; }
 
    /* Update date list */
    temp = a;
    while (temp) {
        if (strcmp(temp->pname, name) == 0) {
            if (DoB && DoB[0]) setBirthD(temp, DoB);
            if (DoD && DoD[0]) setDeathD(temp, DoD);
            break;
        }
        temp = temp->next;
    }
 
    /* Rewrite file */
    f = fopen("testfile.txt", "r");
    if (!f) { printf("Cannot open file.\n"); return s; }
    FILE *tmp = fopen("temp_upd.txt", "w");
    if (!tmp) { fclose(f); return s; }
 
    while (fgets(buffer, sizeof(buffer), f)) {
        if (strstr(buffer, name)) {
            /* Replace line with updated data */
            fprintf(tmp, "%s {%s-%s}=%s\n", name,
                    DoB   ? DoB        : "",
                    DoD   ? DoD        : "",
                    definition ? definition : "");
        } else {
            fputs(buffer, tmp);
        }
    }
    fclose(f); fclose(tmp);
    remove("testfile.txt");
    rename("temp_upd.txt", "testfile.txt");
    printf("'%s' updated successfully.\n", name);
    return s;

}
        
bool isPalindrome(char* str)
{
        int len=strlen(str);
        for(int i=0;i<len/2;i++)
        {
            if(str[i]!=str[len-1-i])
            {
                return false;
            }
        }
        return true;
}


TList *countPersonality(TList *s, char *prt)
{ 
    TList *temp = s;
    TList *result_head = NULL, *result_tail = NULL, *newNode;
 
    if (!s)   { printf("List is Empty!\n");  return NULL; }
    if (!prt) { printf("Date is NULL!\n");   return NULL; }
 
    while (temp) {
        if (strncmp(temp->pbirthday, prt, 4) == 0 ||
            strncmp(temp->pdeathday, prt, 4) == 0 ||
            strstr(temp->pdescription, prt)) {
 
            newNode = (TList *)malloc(sizeof(TList));
            if (!newNode) break;
            setName(newNode, temp->pname);
            setDescription(newNode, temp->pdescription);
            setBirthD(newNode, temp->pbirthday);
            setDeathD(newNode, temp->pdeathday);
            newNode->next = newNode->prev = NULL;
 
            if (!result_head) { result_head = result_tail = newNode; }
            else {
                result_tail->next = newNode;
                newNode->prev     = result_tail;
                result_tail       = newNode;
            }
        }
        temp = temp->next;
    }
    if (!result_head)
        printf("No personality matches date/year: %s\n", prt);
    return result_head;

}

TList* inserSorted(TList* head,char* word)
    {
        struct TList* new;
        struct TList* temp=head;
        struct TList* prev=NULL;
        if(temp==NULL)
        {
            new=(TList*)malloc(sizeof(TList));
            setName(new,word);
            setNext(new,NULL);
            head=new;
            return head;
        }
        if(strcmp(word,head->pname)<0)
        {
            new=(TList*)malloc(sizeof(TList));
            setName(new,word);
            setNext(new,head);
            head=new;
            return head;
        }
        while (temp!=NULL && strcmp(word,temp->pname)>0)
        {
            prev=temp;
            temp=temp->next;
        }
            new=(TList*)malloc(sizeof(TList));
            setName(new,word);
            setNext(new,temp);
            prev->next=new;
            return head;
    }



TList *mergeNodes(TList *s, TList *a)
{
    TList *ts = s, *ta;
    TList *head = NULL, *tail = NULL, *newNode;
 
    if (!s) { printf("Detailed list is Empty!\n"); return NULL; }
 
    while (ts) {
        newNode = (TList *)malloc(sizeof(TList));
        if (!newNode) break;
 
        setName(newNode, ts->pname);
        setDescription(newNode, ts->pdescription);
        setBirthD(newNode, ts->pbirthday);
        setDeathD(newNode, ts->pdeathday);
        newNode->next = newNode->prev = NULL;
 
        /* Enrich with dates from a */
        ta = a;
        while (ta) {
            if (strcmp(ta->pname, ts->pname) == 0) {
                setBirthD(newNode, ta->pbirthday);
                setDeathD(newNode, ta->pdeathday);
                break;
            }
            ta = ta->next;
        }
 
        if (!head) { head = tail = newNode; }
        else {
            tail->next    = newNode;
            newNode->prev = tail;
            tail          = newNode;
        }
        ts = ts->next;
    }
    return head;

}


TList* similarPersonality(TList *s, char *word)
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


TList *addPersonality(TList *s, TList *a,char *name, char *DoB, char *DoD)
{
    TList *newS, *newA, *temp;
    FILE  *f;
 
    if (!name) { printf("Name is NULL!\n"); return s; }
 
    /* Build detailed node */
    newS = (TList *)malloc(sizeof(TList));
    if (!newS) { printf("Memory error\n"); return s; }
    setName(newS, name);
    setDescription(newS, "");
    setBirthD(newS, DoB ? DoB : "");
    setDeathD(newS, DoD ? DoD : "");
    newS->next = newS->prev = NULL;
 
    /* Append to s */
    if (!s) { s = newS; }
    else {
        temp = s;
        while (temp->next) temp = temp->next;
        temp->next   = newS;
        newS->prev   = temp;
    }
 
    /* Build date node */
    newA = (TList *)malloc(sizeof(TList));
    if (newA) {
        setName(newA, name);
        setDescription(newA, "");
        setBirthD(newA, DoB ? DoB : "");
        setDeathD(newA, DoD ? DoD : "");
        newA->next = newA->prev = NULL;
 
        if (!a) { a = newA; }
        else {
            temp = a;
            while (temp->next) temp = temp->next;
            temp->next   = newA;
            newA->prev   = temp;
        }
    }
 
    /* Write to file */
    f = fopen("testfile.txt", "a");
    if (f) {
        fprintf(f, "%s {%s-%s}=\n", name,
                DoB ? DoB : "", DoD ? DoD : "");
        fclose(f);
    }
    printf("Personality '%s' added successfully.\n", name);
    return s;

}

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




//---------------------Queues--------------------------------//

TQueue *sName(TList *s)
{
    TList *temp = s;
    int    count = 0, i, j;
    TList **arr;
    TQueue *result = NULL;
 
    if (!s) { printf("List is Empty!\n"); return NULL; }
 
    while (temp) { count++; temp = temp->next; }
    arr = (TList **)malloc(count * sizeof(TList *));
    if (!arr) { printf("Memory error\n"); return NULL; }
 
    temp = s;
    for (i = 0; i < count; i++) { arr[i] = temp; temp = temp->next; }
 
    /* Count words helper */
    #define WC(str) wordCount(str)
 
    /* Insertion sort by word count */
    for (i = 1; i < count; i++) {
        TList *key = arr[i];
        int    kw  = WC(arr[i]->pname);
        j = i - 1;
        while (j >= 0 && WC(arr[j]->pname) > kw) {
            arr[j+1] = arr[j]; j--;
        }
        arr[j+1] = key;
    }
    #undef WC
 
    for (i = 0; i < count; i++)
        result = tm_enqueue(result, arr[i]);
 
    free(arr);
    return result;

}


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

TQueue *toQueue(TList *merged)
{
    TList  *temp   = merged;
    TQueue *result = NULL;
 
    if (!merged) { printf("Merged list is Empty!\n"); return NULL; }
 
    do {
        result = tm_enqueue(result, temp);
        temp   = temp->next;
    } while (temp && temp != merged); /* handle circular */
 
    return result;

}









