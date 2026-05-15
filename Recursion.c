#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "Recursion.h"



//------------------------Main Functions----------------------------------------------------------------------//



static int countRec(FILE *f, char *name)
{
    char buffer[300];
    if (fgets(buffer, sizeof(buffer), f) == NULL) return 0;
    return (strstr(buffer, name) ? 1 : 0) + countRec(f, name);
}


int countOccurence(FILE *f, char *name)
{
    int count;
    if (!name) return 0;
    f = fopen("testfile.txt", "r");
    if (!f) { printf("Cannot open file.\n"); return 0; }
    count = countRec(f, name);
    fclose(f);
    printf("'%s' appears in %d line(s).\n", name, count);
    return count;
}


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

static FILE *repOutFile = NULL;
 
static void replaceRec(FILE *f, char *name, char *DoB, char *DoD)
{
    char buffer[300];
    if (fgets(buffer, sizeof(buffer), f) == NULL) return;
 
    if (strstr(buffer, name)) {
        /* Rebuild line with new dates, keep description if present */
        char desc[200] = "";
        char eq = '=';
        char *eqpos = strchr(buffer, eq);
        if (eqpos) strncpy(desc, eqpos + 1, 199);
        /* Remove newline from desc */
        int dlen = strlen(desc);
        while (dlen > 0 && (desc[dlen-1]=='\n'||desc[dlen-1]=='\r'))
            desc[--dlen] = '\0';
        fprintf(repOutFile, "%s {%s-%s}=%s\n", name, DoB, DoD, desc);
    } else {
        fputs(buffer, repOutFile);
    }
 
    replaceRec(f, name, DoB, DoD);
}

void replaceOccurence(FILE *f, char *name, char *DoB, char *DoD)
{
    if (!name) return;
    f = fopen("testfile.txt", "r");
    if (!f) { printf("Cannot open file.\n"); return; }
 
    repOutFile = fopen("temp_rep.txt", "w");
    if (!repOutFile) { fclose(f); return; }
 
    replaceRec(f, name, DoB, DoD);
 
    fclose(f); fclose(repOutFile); repOutFile = NULL;
    remove("testfile.txt");
    rename("temp_rep.txt", "testfile.txt");
    printf("All occurrences of '%s' replaced with dates %s-%s.\n",
           name, DoB, DoD);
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



static void subseqRec(char *word, int idx, char *current, int clen)
{
    if (idx == (int)strlen(word)) {
        current[clen] = '\0';
        if (clen > 0) printf("  %s\n", current);
        return;
    }
    /* Include current character */
    current[clen] = word[idx];
    subseqRec(word, idx + 1, current, clen + 1);
 
    /* Skip current character */
    subseqRec(word, idx + 1, current, clen);
}
 
void subseqName(char *word)
{
    char buf[200];
    if (!word || !*word) { printf("Empty word.\n"); return; }
    printf("Subsequences of '%s':\n", word);
    subseqRec(word, 0, buf, 0);
}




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


int distinctSubseqWord(char *event)
{
    int    n, i, last[256], dup;
    int   *dp;
 
    if (!event || !*event) return 0;
 
    n  = strlen(event);
    dp = (int *)calloc(n + 1, sizeof(int));
    if (!dp) return 0;
 
    for (i = 0; i < 256; i++) last[i] = -1;
    dp[0] = 1;  /* empty subsequence */
 
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)event[i];
        dp[i+1] = 2 * dp[i];
        if (last[c] != -1)
            dp[i+1] -= (last[c] == 0) ? 1 : dp[last[c]-1];
        last[c] = i + 1;
    }
 
    dup = dp[n] - 1; /* subtract empty subsequence */
    free(dp);
    printf("Distinct subsequences of '%s': %d\n", event, dup);
    return dup;
}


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

