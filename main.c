/*
 * main.c  –  History of Algeria Database
 * Interactive terminal menu for the ALSDS project
 * NSCS – 1st Year – 2025/2026
 *
 * Compile:
 *   gcc -Wall -std=c99 main.c LLists_Queues.c Teammate.c Trees.c -o algeria_db
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>
#include "LLists&Queues.h"
#include "Trees.h"

/* ============================================================
   ANSI COLOR CODES
   ============================================================ */
#define GRN   "\033[0;32m"
#define BLD   "\033[1;32m"
#define CYN   "\033[0;36m"
#define YLW   "\033[1;33m"
#define RED   "\033[1;31m"
#define WHT   "\033[1;37m"
#define DIM   "\033[2;32m"
#define BLU   "\033[0;34m"
#define MAG   "\033[0;35m"
#define RST   "\033[0m"
#define BOLD  "\033[1m"
#define ULINE "\033[4m"

/* ============================================================
   GLOBAL STATE  – loaded once at startup
   ============================================================ */
static TList  *g_detList   = NULL;  /* detailed list  (name + desc)       */
static TList  *g_dateList  = NULL;  /* date list      (name + birth/death) */
static TList  *g_evtList   = NULL;  /* events list                         */
static TStack *g_stack     = NULL;  /* merged stack                        */
static TTree  *g_tree      = NULL;  /* BST                                 */

/* ============================================================
   TERMINAL HELPERS
   ============================================================ */
static void clear_screen(void) { printf("\033[2J\033[H"); }

static void print_line(char c, int width, const char *color)
{
    int i;
    printf("%s", color);
    for (i = 0; i < width; i++) putchar(c);
    printf("%s\n", RST);
}

static void center(const char *text, int width, const char *color)
{
    int len = (int)strlen(text);
    int pad = (width - len) / 2;
    if (pad < 0) pad = 0;
    printf("%*s%s%s%s\n", pad, "", color, text, RST);
}

static void flush_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

static void pause_enter(void)
{
    printf("\n  %s[ Press ENTER to return... ]%s", DIM, RST);
    flush_input();
}

static void get_input(const char *prompt, char *buf, int size)
{
    printf("  %s%s%s ", CYN, prompt, RST);
    if (fgets(buf, size, stdin)) {
        int len = strlen(buf);
        if (len > 0 && buf[len-1] == '\n') buf[len-1] = '\0';
    }
}

/* ============================================================
   HEADER BANNER
   ============================================================ */
static void draw_header(const char *subtitle)
{
    time_t     t  = time(NULL);
    struct tm *tm = localtime(&t);
    char       timebuf[64];
    strftime(timebuf, sizeof(timebuf), "%A  %d %B %Y   %H:%M:%S", tm);

    clear_screen();
    printf("\n");
    print_line('=', 72, BLD);

    center("   ██████╗ ██╗     ███████╗███████╗██████╗  █████╗   ", 72, BLD);
    center("   ██╔══██╗██║     ██╔════╝██╔════╝██╔══██╗██╔══██╗  ", 72, BLD);
    center("   ███████║██║     ███████╗███████╗██║  ██║███████║  ", 72, GRN);
    center("   ██╔══██║██║     ╚════██║╚════██║██║  ██║██╔══██║  ", 72, GRN);
    center("   ██║  ██║███████╗███████║███████║██████╔╝██║  ██║  ", 72, DIM);
    center("   ╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝╚═════╝ ╚═╝  ╚═╝  ", 72, DIM);

    printf("\n");
    center("HISTORY OF ALGERIA  ─  DYNAMIC DATA STRUCTURES", 72, WHT);
    center(subtitle, 72, CYN);
    printf("\n");
    center(timebuf, 72, DIM);
    printf("\n");
    print_line('=', 72, BLD);
    printf("\n");
}

/* ============================================================
   STATUS BAR  – shows how many nodes are loaded
   ============================================================ */
static int list_len(TList *h)
{
    int n = 0;
    TList *t = h;
    if (!h) return 0;
    do { n++; t = t->next; } while (t && t != h);
    return n;
}


static void draw_status(void)
{
    printf("  %s%-20s%s  %s%-20s%s  %s%-20s%s\n",
           DIM, "Detailed List", RST,
           DIM, "Date List",     RST,
           DIM, "BST",           RST);
    printf("  %s%-20d%s  %s%-20d%s  %s%-20s%s\n",
           GRN, list_len(g_detList),  RST,
           GRN, list_len(g_dateList), RST,
           GRN, g_tree ? "loaded" : "empty", RST);
    printf("\n");
    print_line('-', 72, DIM);
    printf("\n");
}

/* ============================================================
   SUB-MENU RENDERER
   ============================================================ */
typedef struct { const char *key; const char *label; const char *desc; } MenuItem;

static void draw_menu(const char *title, const char *color,
                      MenuItem *items, int count)
{
    int i;
    printf("  %s%s%s\n\n", color, title, RST);

    for (i = 0; i < count; i++) {
        printf("    %s[%s]%s  %s%-28s%s  %s%s%s\n",
               color, items[i].key, RST,
               WHT,  items[i].label, RST,
               DIM,  items[i].desc,  RST);
    }
    printf("\n");
    print_line('-', 72, DIM);
    printf("    %s[0]%s  %sBack / Return%s\n\n", RED, RST, DIM, RST);
}

static char prompt_choice(const char *prompt)
{
    char buf[8];
    printf("  %s%s%s ", CYN, prompt, RST);
    if (fgets(buf, sizeof(buf), stdin))
        return toupper((unsigned char)buf[0]);
    return '0';
}

/* ============================================================
   PRINT HELPERS
   ============================================================ */
static void print_list(TList *h, const char *label)
{
    int i = 0;
    TList *t = h;
    print_line('-', 72, DIM);
    printf("  %s%s%s\n", YLW, label, RST);
    print_line('-', 72, DIM);
    if (!h) { printf("  %s(empty)%s\n", DIM, RST); return; }
    do {
        printf("  %s[%2d]%s  %-30s  birth:%s%-6s%s  death:%s%-6s%s\n",
               GRN, ++i, RST,
               t->pname,
               CYN, t->pbirthday, RST,
               CYN, t->pdeathday, RST);
        if (t->pdescription[0])
            printf("        %s%s%s\n", DIM, t->pdescription, RST);
        t = t->next;
    } while (t && t != h);
    print_line('-', 72, DIM);
    printf("  %sTotal: %d node(s)%s\n", DIM, i, RST);
}

static void print_queue(TQueue *q, const char *label)
{
    int i = 0;
    print_line('-', 72, DIM);
    printf("  %s%s%s\n", YLW, label, RST);
    print_line('-', 72, DIM);
    if (!q) { printf("  %s(empty)%s\n", DIM, RST); return; }
    while (q) {
        printf("  %s[%2d]%s  %-30s  birth:%s%-6s%s  death:%s%-6s%s\n",
               GRN, ++i, RST,
               q->data->pname,
               CYN, q->data->pbirthday, RST,
               CYN, q->data->pdeathday, RST);
        q = q->next;
    }
    print_line('-', 72, DIM);
    printf("  %sTotal: %d node(s)%s\n", DIM, i, RST);
}

static void print_stack(TStack *s, const char *label)
{
    int i = 0;
    print_line('-', 72, DIM);
    printf("  %s%s%s  %s(top → bottom)%s\n", YLW, label, RST, DIM, RST);
    print_line('-', 72, DIM);
    if (!s) { printf("  %s(empty)%s\n", DIM, RST); return; }
    while (s) {
        printf("  %s[%2d]%s  %-30s  birth:%s%-6s%s  death:%s%-6s%s\n",
               MAG, ++i, RST,
               s->pname,
               CYN, s->pbirthday, RST,
               CYN, s->pdeathday, RST);
        if (s->pdescription[0])
            printf("        %s%s%s\n", DIM, s->pdescription, RST);
        s = s->next;
    }
    print_line('-', 72, DIM);
    printf("  %sTotal: %d node(s)%s\n", DIM, i, RST);
}


/* ============================================================
   LOAD / RELOAD DATA
   ============================================================ */
static void reload_data(void)
{
    printf("  %sLoading data from testfile.txt ...%s\n", DIM, RST);
    g_detList  = getPersonality(NULL);
    g_dateList = getDatePersonality(NULL);
    g_evtList  = NULL;   /* events embedded in g_detList for now */
    g_tree     = fillTree(NULL);

    /* Build stack from merged list */
    TList *merged = mergeNodes(g_detList, g_dateList);
    if (merged) g_stack = toStack(merged);

    printf("  %sLoaded: %d personalities, %d dates, BST ready.%s\n\n",
           GRN, list_len(g_detList), list_len(g_dateList), RST);
}

/* ============================================================
   MODULE SECTIONS
   ============================================================ */

/* ── SECTION 2: LINKED LISTS & QUEUES ── */
static void menu_lists(void)
{
    char choice, buf1[60], buf2[20], buf3[20], buf4[200];

    MenuItem items[] = {
        {"1",  "Display Personality List",     "name + description"},
        {"2",  "Display Date List",            "name + birth/death"},
        {"3",  "Search by Birth Year",         "getInfoByDates"},
        {"4",  "Search by Death Year",         "getInfoByDates2"},
        {"5",  "Sort Alphabetically",          "sortWord"},
        {"6",  "Sort by Name Length",          "sortWord2"},
        {"7",  "Sort by Age",                  "sortPersonality"},
        {"8",  "Delete Personality",           "from lists + file"},
        {"9",  "Update Personality",           "definition/dates"},
        {"A",  "Similar by Year",              "similarPersonality"},
        {"B",  "Count by Date",                "countPersonality"},
        {"C",  "Palindrome Names",             "palindromeName"},
        {"D",  "Merge → Bidirectional List",   "mergeNodes"},
        {"E",  "Merge → Circular List",        "merge2Nodes"},
        {"F",  "Add Personality",              "addPersonality"},
        {"G",  "Add Event",                    "addEvents"},
        {"H",  "Queue: Sort by Word Count",    "sName"},
        {"I",  "Queue: Sort by Age",           "ageP"},
        {"J",  "Queue: From Merged List",      "toQueue"},
    };

    while (1) {
        draw_header("LINKED LISTS & QUEUES");
        draw_status();
        draw_menu("── Section 2: Linked Lists & Queues ──", GRN, items, 19);
        choice = prompt_choice("Enter choice >");

        switch (choice) {
            case '1':
                draw_header("Personality List"); draw_status();
                print_list(g_detList, "Detailed List (name + description)");
                break;
            case '2':
                draw_header("Date List"); draw_status();
                print_list(g_dateList, "Date List (name + birth/death)");
                break;
            case '3': {
                draw_header("Search by Birth Year"); draw_status();
                get_input("Enter birth year (YYYY):", buf1, 20);
                TList dob; strcpy(dob.pbirthday, buf1); dob.next = dob.prev = NULL;
                getInfoByDates(g_detList, &dob);
                break;
            }
            case '4': {
                draw_header("Search by Death Year"); draw_status();
                get_input("Enter death year (YYYY):", buf1, 20);
                TList dod; strcpy(dod.pdeathday, buf1); dod.next = dod.prev = NULL;
                getInfoByDates2(g_detList, &dod);
                break;
            }
            case '5':
                draw_header("Sort Alphabetically"); draw_status();
                g_detList = sortWord(g_detList);
                print_list(g_detList, "Sorted alphabetically");
                break;
            case '6':
                draw_header("Sort by Name Length"); draw_status();
                g_dateList = sortWord2(g_dateList);
                print_list(g_dateList, "Sorted by name length");
                break;
            case '7':
                draw_header("Sort by Age"); draw_status();
                g_dateList = sortPersonality(g_dateList);
                print_list(g_dateList, "Sorted by age (youngest first)");
                break;
            case '8':
                draw_header("Delete Personality"); draw_status();
                get_input("Enter name to delete:", buf1, 50);
                g_detList = deletepersonality(NULL, g_detList, g_dateList, buf1);
                break;
            case '9':
                draw_header("Update Personality"); draw_status();
                get_input("Name to update:", buf1, 50);
                get_input("New description:", buf4, 200);
                get_input("New birth year:", buf2, 20);
                get_input("New death year:", buf3, 20);
                g_detList = updatePersonality(NULL, g_detList, g_dateList,
                                              buf1, buf4, buf2, buf3);
                break;
            case 'A':
                draw_header("Similar by Year"); draw_status();
                get_input("Enter year (YYYY):", buf1, 20);
                { TList *r = similarPersonality(g_dateList, buf1);
                  print_list(r, "Personalities matching year"); }
                break;
            case 'B':
                draw_header("Count by Date"); draw_status();
                get_input("Enter year/date to search:", buf1, 20);
                { TList *r = countPersonality(g_detList, buf1);
                  print_list(r, "Personalities matching date"); }
                break;
            case 'C':
                draw_header("Palindrome Names"); draw_status();
                { TList *r = palindromeName(g_detList);
                  print_list(r, "Palindrome words (sorted)"); }
                break;
            case 'D':
                draw_header("Merge → Bidirectional"); draw_status();
                { TList *r = mergeNodes(g_detList, g_dateList);
                  print_list(r, "Bidirectional merged list"); }
                break;
            case 'E':
                draw_header("Merge → Circular"); draw_status();
                { TList *r = merge2Nodes(g_detList, g_dateList);
                  print_list(r, "Circular merged list (first 20)"); }
                break;
            case 'F':
                draw_header("Add Personality"); draw_status();
                get_input("Name:", buf1, 50);
                get_input("Birth year:", buf2, 20);
                get_input("Death year:", buf3, 20);
                g_detList = addPersonality(g_detList, g_dateList, buf1, buf2, buf3);
                break;
            case 'G':
                draw_header("Add Event"); draw_status();
                get_input("Event name:", buf1, 50);
                get_input("Date range (YYYY-YYYY):", buf2, 20);
                g_evtList = addEvents(g_evtList, buf1, buf2);
                break;
            case 'H':
                draw_header("Queue: Sort by Word Count"); draw_status();
                { TQueue *q = sName(g_detList);
                  print_queue(q, "Queue sorted by name word count"); }
                break;
            case 'I':
                draw_header("Queue: Sort by Age"); draw_status();
                { TQueue *q = ageP(g_dateList);
                  print_queue(q, "Queue sorted by age"); }
                break;
            case 'J':
                draw_header("Queue: From Merged List"); draw_status();
                { TList *m = mergeNodes(g_detList, g_dateList);
                  TQueue *q = toQueue(m);
                  print_queue(q, "Queue from merged list"); }
                break;
            case '0': return;
            default:
                printf("  %sInvalid choice.%s\n", RED, RST);
                break;
        }
        pause_enter();
    }
}

/* ── SECTION 3: STACKS ── */
static void menu_stacks(void)
{
    char choice, buf1[60], buf2[200], buf3[20], buf4[20];

    MenuItem items[] = {
        {"1", "Display Stack",              "top → bottom"},
        {"2", "Convert List → Stack",       "toStack"},
        {"3", "Search in Stack",            "getInfoPersonality"},
        {"4", "Sort Stack Alphabetically",  "sortNameStack"},
        {"5", "Delete from Stack",          "deleteName"},
        {"6", "Update Stack Entry",         "updateStack"},
        {"7", "Stack → Sorted Queue",       "stackToQueue"},
        {"8", "Stack → Bidirectional List", "stackToList"},
        {"9", "Add to Sorted Stack",        "addNameStack"},
        {"A", "Sort by Description Length", "definitionStack"},
        {"B", "Split: Short / Long Descs",  "pronunciationStack"},
        {"C", "Smallest Description",       "getSmallest"},
        {"D", "Overlapping Date Ranges",    "continuousSearch"},
        {"E", "Was Personality Killed?",    "isPersonalityKilled"},
        {"F", "Reverse Stack (recursive)",  "recRevStack"},
    };

    while (1) {
        draw_header("STACKS");
        draw_status();
        draw_menu("── Section 3: Stacks ──", MAG, items, 15);
        choice = prompt_choice("Enter choice >");

        switch (choice) {
            case '1':
                draw_header("Display Stack"); draw_status();
                print_stack(g_stack, "Current Stack");
                break;
            case '2':
                draw_header("List → Stack"); draw_status();
                { TList *m = mergeNodes(g_detList, g_dateList);
                  g_stack = toStack(m);
                  print_stack(g_stack, "Stack from merged list"); }
                break;
            case '3':
                draw_header("Search in Stack"); draw_status();
                get_input("Name to search:", buf1, 50);
                getInfoPersonality(g_stack, buf1);
                break;
            case '4':
                draw_header("Sort Stack Alphabetically"); draw_status();
                g_stack = sortNameStack(g_stack);
                print_stack(g_stack, "Sorted stack");
                break;
            case '5':
                draw_header("Delete from Stack"); draw_status();
                get_input("Name to delete:", buf1, 50);
                g_stack = deleteName(g_stack, buf1);
                break;
            case '6':
                draw_header("Update Stack Entry"); draw_status();
                get_input("Name:", buf1, 50);
                get_input("New description:", buf2, 200);
                get_input("New birth year:", buf3, 20);
                get_input("New death year:", buf4, 20);
                g_stack = updateStack(g_stack, buf1, buf2, buf3, buf4);
                break;
            case '7':
                draw_header("Stack → Sorted Queue"); draw_status();
                { TQueue *q = stackToQueue(g_stack);
                  print_queue(q, "Queue from stack"); }
                break;
            case '8':
                draw_header("Stack → Bidirectional List"); draw_status();
                { TList *l = stackToList(g_stack);
                  print_list(l, "Bidirectional sorted list from stack"); }
                break;
            case '9':
                draw_header("Add to Sorted Stack"); draw_status();
                get_input("Name:", buf1, 50);
                get_input("Description:", buf2, 200);
                get_input("Birth year:", buf3, 20);
                get_input("Death year:", buf4, 20);
                g_stack = addNameStack(g_stack, buf1, buf2, buf3, buf4);
                print_stack(g_stack, "Stack after insertion");
                break;
            case 'A':
                draw_header("Sort by Description Length"); draw_status();
                g_stack = definitionStack(g_stack);
                print_stack(g_stack, "Stack sorted by definition word count");
                break;
            case 'B': {
                draw_header("Short / Long Descriptions"); draw_status();
                TStack *longS = NULL;
                TStack *shortS = pronunciationStack(g_stack, &longS);
                print_stack(shortS, "SHORT descriptions (<=5 words)");
                printf("\n");
                print_stack(longS,  "LONG  descriptions ( >5 words)");
                break;
            }
            case 'C':
                draw_header("Smallest Description"); draw_status();
                getSmallest(g_stack);
                break;
            case 'D':
                draw_header("Overlapping Date Ranges"); draw_status();
                continuousSearch(g_stack);
                break;
            case 'E':
                draw_header("Was Personality Killed?"); draw_status();
                get_input("Enter personality name:", buf1, 50);
                { bool k = isPersonalityKilled(buf1);
                  printf("  Result: %s%s%s\n",
                         k ? RED : GRN,
                         k ? "YES – recorded as killed" : "NO – not recorded as killed",
                         RST); }
                break;
            case 'F':
                draw_header("Reverse Stack (recursive)"); draw_status();
                g_stack = recRevStack(g_stack);
                print_stack(g_stack, "Reversed stack");
                break;
            case '0': return;
            default:
                printf("  %sInvalid choice.%s\n", RED, RST);
                break;
        }
        pause_enter();
    }
}

/* ── SECTION 4: BST ── */
static void menu_bst(void)
{
    char choice, buf1[60], buf2[60], buf3[200], buf4[20], buf5[20];

    MenuItem items[] = {
        {"1", "Display BST (in-order)",     "sorted alphabetically"},
        {"2", "Display BST (pre-order)",    "root → left → right"},
        {"3", "Display BST (post-order)",   "left → right → root"},
        {"4", "Fill BST from File",         "fillTree"},
        {"5", "Stack → BST",               "toTree"},
        {"6", "Search in BST",              "getInfoNameTree"},
        {"7", "Add to BST",                "addNameBST"},
        {"8", "Delete from BST",            "deleteNameBST"},
        {"9", "Update BST Entry",           "updateNameBST"},
        {"A", "Height & Size",              "heightSizeBST"},
        {"B", "Count in Year Range",        "countNodesRange"},
        {"C", "Lowest Common Ancestor",     "lowestCommonAncestor"},
        {"D", "In-order Successor",         "inOrderSuccessor"},
        {"E", "Mirror BST",                 "BSTMirror"},
        {"F", "Is BST Balanced?",           "isBalancedBST"},
        {"G", "Merge Two BSTs",             "BTSMerge"},
    };

    while (1) {
        draw_header("BINARY SEARCH TREE (BST)");
        draw_status();
        draw_menu("── Section 4: Binary Search Tree ──", CYN, items, 16);
        choice = prompt_choice("Enter choice >");

        switch (choice) {
            case '1':
                draw_header("BST In-Order"); draw_status();
                printf("  %sIn-order (alphabetical):%s\n\n", YLW, RST);
                traversalBSTinOrder(g_tree);
                break;
            case '2':
                draw_header("BST Pre-Order"); draw_status();
                printf("  %sPre-order (root first):%s\n\n", YLW, RST);
                traversalBSTpreOrder(g_tree);
                break;
            case '3':
                draw_header("BST Post-Order"); draw_status();
                printf("  %sPost-order (children first):%s\n\n", YLW, RST);
                traversalBSTpostOrder(g_tree);
                break;
            case '4':
                draw_header("Fill BST from File"); draw_status();
                g_tree = fillTree(NULL);
                printf("  %sBST reloaded from testfile.txt%s\n", GRN, RST);
                break;
            case '5':
                draw_header("Stack → BST"); draw_status();
                g_tree = toTree(g_stack);
                printf("  %sBST built from stack.%s\n", GRN, RST);
                break;
            case '6':
                draw_header("Search in BST"); draw_status();
                get_input("Name to search:", buf1, 50);
                getInfoNameTree(g_tree, buf1);
                break;
            case '7':
                draw_header("Add to BST"); draw_status();
                get_input("Name:", buf1, 50);
                get_input("Description:", buf3, 200);
                get_input("Birth year:", buf4, 20);
                get_input("Death year:", buf5, 20);
                g_tree = addNameBST(g_tree, buf1, buf3, buf4, buf5);
                printf("  %sInserted '%s' into BST.%s\n", GRN, buf1, RST);
                break;
            case '8':
                draw_header("Delete from BST"); draw_status();
                get_input("Name to delete:", buf1, 50);
                g_tree = deleteNameBST(g_tree, buf1);
                break;
            case '9':
                draw_header("Update BST Entry"); draw_status();
                get_input("Name to update:", buf1, 50);
                get_input("New description:", buf3, 200);
                get_input("New birth year:", buf4, 20);
                get_input("New death year:", buf5, 20);
                g_tree = updateNameBST(g_tree, buf1, buf3, buf4, buf5);
                break;
            case 'A':
                draw_header("Height & Size"); draw_status();
                heightSizeBST(g_tree);
                break;
            case 'B': {
                int l, h;
                draw_header("Count in Year Range"); draw_status();
                get_input("From year:", buf1, 20);
                get_input("To   year:", buf2, 20);
                l = atoi(buf1); h = atoi(buf2);
                printf("  %sNodes with birth year in [%d-%d]: %d%s\n",
                       GRN, l, h, countNodesRange(g_tree, l, h), RST);
                break;
            }
            case 'C':
                draw_header("Lowest Common Ancestor"); draw_status();
                get_input("Name 1:", buf1, 50);
                get_input("Name 2:", buf2, 50);
                lowestCommonAncestor(g_tree, buf1, buf2);
                break;
            case 'D':
                draw_header("In-order Successor"); draw_status();
                get_input("Node name:", buf1, 50);
                inOrderSuccessor(g_tree, buf1);
                break;
            case 'E':
                draw_header("Mirror BST"); draw_status();
                g_tree = BSTMirror(g_tree);
                printf("  %sBST mirrored.%s\n", GRN, RST);
                printf("  %sNote: tree is no longer a valid BST after mirroring.%s\n",
                       DIM, RST);
                break;
            case 'F':
                draw_header("Is BST Balanced?"); draw_status();
                isBalancedBST(g_tree);
                break;
            case 'G': {
                draw_header("Merge Two BSTs"); draw_status();
                printf("  %sBuilding a second BST from the stack to merge...%s\n",
                       DIM, RST);
                TTree *t2 = toTree(g_stack);
                g_tree = BTSMerge(g_tree, t2);
                printf("  %sTrees merged into balanced BST.%s\n", GRN, RST);
                break;
            }
            case '0': return;
            default:
                printf("  %sInvalid choice.%s\n", RED, RST);
                break;
        }
        pause_enter();
    }
}

/* ── SECTION 5: RECURSION ── */
static void menu_recursion(void)
{
    char choice, buf1[60], buf2[20], buf3[20];

    MenuItem items[] = {
        {"1", "Count Occurrences in File",   "countOccurence"},
        {"2", "Remove from File",            "removeOccurence"},
        {"3", "Replace Dates in File",       "replaceOccurence"},
        {"4", "Name Permutations",           "namePermutation"},
        {"5", "Generate Subsequences",       "subseqName"},
        {"6", "Events in Date Range",        "longestSubyear"},
        {"7", "Count Distinct Subsequences", "distinctSubseqWord"},
        {"8", "Is Palindrome?",              "isPalindromeWord"},
    };

    while (1) {
        draw_header("RECURSION MODULES");
        draw_status();
        draw_menu("── Section 5: Recursion ──", YLW, items, 8);
        choice = prompt_choice("Enter choice >");

        switch (choice) {
            case '1':
                draw_header("Count Occurrences"); draw_status();
                get_input("Name to count:", buf1, 50);
                countOccurence(NULL, buf1);
                break;
            case '2':
                draw_header("Remove from File"); draw_status();
                get_input("Word/name to remove:", buf1, 50);
                printf("  %sAre you sure? (y/N): %s", RED, RST);
                { char c = getchar(); flush_input();
                  if (c == 'y' || c == 'Y') removeOccurence(NULL, buf1); }
                break;
            case '3':
                draw_header("Replace Dates in File"); draw_status();
                get_input("Name to replace:", buf1, 50);
                get_input("New birth year:", buf2, 20);
                get_input("New death year:", buf3, 20);
                replaceOccurence(NULL, buf1, buf2, buf3);
                break;
            case '4':
                draw_header("Name Permutations"); draw_status();
                get_input("Enter name/word:", buf1, 50);
                printf("  %sWarning: %d! = many results for long names.%s\n\n",
                       YLW, (int)strlen(buf1), RST);
                namePermutation(buf1);
                break;
            case '5':
                draw_header("Generate Subsequences"); draw_status();
                get_input("Enter word:", buf1, 50);
                printf("  %sWarning: generates 2^%d subsequences.%s\n\n",
                       YLW, (int)strlen(buf1), RST);
                subseqName(buf1);
                break;
            case '6':
                draw_header("Events in Date Range"); draw_status();
                get_input("From year:", buf2, 20);
                get_input("To   year:", buf3, 20);
                longestSubyear(buf2, buf3, g_dateList);
                break;
            case '7':
                draw_header("Count Distinct Subsequences"); draw_status();
                get_input("Enter word/event:", buf1, 50);
                distinctSubseqWord(buf1);
                break;
            case '8':
                draw_header("Is Palindrome?"); draw_status();
                get_input("Enter word or phrase:", buf1, 50);
                { bool p = isPalindromeWord(buf1);
                  printf("  \"%s%s%s\" is %s%s%s\n",
                         WHT, buf1, RST,
                         p ? GRN : RED,
                         p ? "a PALINDROME!" : "NOT a palindrome.",
                         RST); }
                break;
            case '0': return;
            default:
                printf("  %sInvalid choice.%s\n", RED, RST);
                break;
        }
        pause_enter();
    }
}

/* ============================================================
   MAIN MENU
   ============================================================ */
static void draw_main_menu(void)
{
    draw_header("MAIN MENU");
    draw_status();

    printf("  %s%s── SELECT A MODULE ──%s\n\n", BOLD, GRN, RST);

    printf("    %s[1]%s  %s%-28s%s  %sLinked Lists, Queues, Sorting%s\n",
           BLD, RST, WHT, "LINKED LISTS & QUEUES", RST, DIM, RST);
    printf("    %s[2]%s  %s%-28s%s  %sPush, Pop, Search, Sort%s\n",
           MAG, RST, WHT, "STACKS", RST, DIM, RST);
    printf("    %s[3]%s  %s%-28s%s  %sInsert, Delete, Traverse%s\n",
           CYN, RST, WHT, "BINARY SEARCH TREE", RST, DIM, RST);
    printf("    %s[4]%s  %s%-28s%s  %sPermutations, Palindromes%s\n",
           YLW, RST, WHT, "RECURSION", RST, DIM, RST);
    printf("    %s[5]%s  %s%-28s%s  %sReload from testfile.txt%s\n",
           BLU, RST, WHT, "RELOAD DATA", RST, DIM, RST);

    printf("\n");
    print_line('-', 72, DIM);
    printf("    %s[0]%s  %sQuit%s\n\n", RED, RST, DIM, RST);
    print_line('=', 72, BLD);
    printf("\n");
}

/* ============================================================
   MAIN
   ============================================================ */
int main(void)
{
    char choice;

    /* Initial data load */
    clear_screen();
    printf("\n");
    print_line('=', 72, BLD);
    center("ALGERIA DATABASE — INITIALIZING", 72, GRN);
    print_line('=', 72, BLD);
    printf("\n");
    reload_data();
    pause_enter();

    while (1) {
        draw_main_menu();
        choice = prompt_choice("root@algeria-db:~$ ");
        printf("\n");

        switch (choice) {
            case '1': menu_lists();     break;
            case '2': menu_stacks();    break;
            case '3': menu_bst();       break;
            case '4': menu_recursion(); break;
            case '5':
                reload_data();
                printf("  %sData reloaded successfully.%s\n", GRN, RST);
                pause_enter();
                break;
            case '0':
                clear_screen();
                printf("\n");
                print_line('=', 72, BLD);
                center("ALGERIA DATABASE — SESSION ENDED", 72, GRN);
                center("Thank you. Goodbye.", 72, DIM);
                print_line('=', 72, BLD);
                printf("\n\n");
                return 0;
            default:
                printf("  %sInvalid choice. Enter 0–5.%s\n", RED, RST);
                pause_enter();
                break;
        }
    }
}
