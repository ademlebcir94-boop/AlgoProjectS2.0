#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "Trees.h"


static TTree *newTreeNode(const char *name, const char *desc,
                          const char *dob,  const char *dod)
{
    TTree *node = (TTree *)malloc(sizeof(TTree));
    if (!node) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    strncpy(node->pname,        name, 49);  node->pname[49]        = '\0';
    strncpy(node->pdescription, desc, 199); node->pdescription[199]= '\0';
    strncpy(node->pbirthday,    dob,  19);  node->pbirthday[19]    = '\0';
    strncpy(node->pdeathday,    dod,  19);  node->pdeathday[19]    = '\0';
    node->left  = NULL;
    node->right = NULL;
    return node;
}



//-----------------------Main Functions-------------------------------------------------------------------//
 


TTree *toTree(TStack *stk)
{
    TStack *temp = stk;
    TTree  *root = NULL;
 
    if (!stk) { printf("Stack is Empty!\n"); return NULL; }
 
    while (temp) {
        root = addNameBST(root, temp->pname, temp->pdescription,
                          temp->pbirthday,   temp->pdeathday);
        temp = temp->next;
    }
    return root;
}



/* ============================================================
   MODULE 2 – fillTree
   Reads testfile.txt and inserts every personality into a BST.
   The BST is ordered alphabetically by pname using addNameBST.
 
   File format expected:
       Name {YYYY-YYYY}=description
   Lines starting with '#' or blank lines are skipped.
 
   We reuse addNameBST (Module 4) for the actual insertion so the
   tree is always kept in a valid BST state.
   ============================================================ */
TTree *fillTree(FILE *f)
{
    TTree *root = NULL;
    char   buffer[300];
    char   fullname[50], dates[25], desc[200];
    char   birth[10], death[10];
 
    f = fopen("testfile.txt", "r");
    if (f == NULL) {
        printf("Error: cannot open testfile.txt\n");
        return NULL;
    }
 
    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        /* Normalize line endings: remove \r and \n */
        int blen = strlen(buffer);
        while (blen > 0 && (buffer[blen-1] == '\n' || buffer[blen-1] == '\r'))
            buffer[--blen] = '\0';
 
        /* Skip comments and blank lines */
        if (buffer[0] == '#' || buffer[0] == '\0') continue;
 
        /*
         * Try to parse:  Name {YYYY-YYYY}=description
         * sscanf format:
         *   %49[^{]   -> name (everything up to '{')
         *   {%24[^}]} -> dates inside braces
         *   =%199[^\n] -> description after '='
         */
        desc[0] = '\0';  /* default empty description */
        if (sscanf(buffer, "%49[^{]{%24[^}]}=%199[^\n]",
                   fullname, dates, desc) >= 2) {
 
            /* Trim ALL trailing whitespace from fullname */
            int len = strlen(fullname);
            while (len > 0 && (unsigned char)fullname[len-1] <= ' ')
                fullname[--len] = '\0';
 
            /* Trim trailing whitespace from desc */
            len = strlen(desc);
            while (len > 0 && (unsigned char)desc[len-1] <= ' ')
                desc[--len] = '\0';
 
            /* Split dates "YYYY-YYYY" into birth and death */
            if (sscanf(dates, "%9[^-]-%9s", birth, death) != 2) {
                strncpy(birth, dates, 9); birth[9] = '\0';
                death[0] = '\0';
            }
 
            root = addNameBST(root, fullname, desc, birth, death);
        }
    }
    fclose(f);
    return root;
}
 


TTree *getInfoNameTree(TTree *tr, char *name)
{
    int cmp;
    if (!tr) { printf("'%s' not found in tree.\n", name); return NULL; }
 
    cmp = strcmp(name, tr->pname);
    if (cmp == 0) {
        printf("Name       : %s\n", tr->pname);
        printf("Description: %s\n", tr->pdescription);
        printf("Birth Date : %s\n", tr->pbirthday);
        printf("Death Date : %s\n", tr->pdeathday);
        return tr;
    }
    return (cmp < 0)
        ? getInfoNameTree(tr->left,  name)
        : getInfoNameTree(tr->right, name);
}



/* ============================================================
   MODULE 4 – addNameBST
   Inserts a new node into the BST in alphabetical order by pname.
   If a node with the same name already exists, it is NOT duplicated;
   we print a message and return the unchanged tree.
   Uses standard recursive BST insertion.
   ============================================================ */
TTree *addNameBST(TTree *tr, char *name, char *description,
                  char *DoB, char *DoD)
{
    int cmp;
 
    /* Base case: empty spot – create the node here */
    if (tr == NULL)
        return newTreeNode(name,
                           description ? description : "",
                           DoB ? DoB : "",
                           DoD ? DoD : "");
 
    cmp = strcmp(name, tr->pname);
 
    if (cmp < 0) {
        /* name comes before current node alphabetically → go left */
        tr->left  = addNameBST(tr->left,  name, description, DoB, DoD);
    } else if (cmp > 0) {
        /* name comes after  current node alphabetically → go right */
        tr->right = addNameBST(tr->right, name, description, DoB, DoD);
    } else {
        /* Duplicate name – do not insert */
        printf("'%s' already exists in the tree. Skipping.\n", name);
    }
 
    return tr;
}
 



TTree *deleteNameBST(TTree *tr, char *name)
{
    TTree *succ, *succParent;
    int    cmp;
 
    if (!tr) { printf("'%s' not found in tree.\n", name); return NULL; }
 
    cmp = strcmp(name, tr->pname);
 
    if (cmp < 0) {
        tr->left  = deleteNameBST(tr->left,  name);
    } else if (cmp > 0) {
        tr->right = deleteNameBST(tr->right, name);
    } else {
        /* Found — handle three cases */
        if (!tr->left && !tr->right) {
            free(tr); return NULL;
        }
        if (!tr->left) {
            TTree *child = tr->right; free(tr); return child;
        }
        if (!tr->right) {
            TTree *child = tr->left;  free(tr); return child;
        }
        /* Two children: find in-order successor (min of right subtree) */
        succParent = tr;
        succ       = tr->right;
        while (succ->left) { succParent = succ; succ = succ->left; }
 
        /* Copy successor data into current node */
        strncpy(tr->pname,        succ->pname,        49);
        strncpy(tr->pdescription, succ->pdescription, 199);
        strncpy(tr->pbirthday,    succ->pbirthday,    19);
        strncpy(tr->pdeathday,    succ->pdeathday,    19);
 
        /* Delete the successor from the right subtree */
        if (succParent == tr)
            tr->right = succ->right;
        else
            succParent->left = succ->right;
        free(succ);
    }
    return tr;
}



/* ============================================================
   MODULE 6 – updateNameBST
   Finds the node with the given name and updates its description,
   date of birth and date of death.
   The BST structure does NOT change because we only update satellite
   data, never the key (pname).
   Returns the root (unchanged structurally).
   ============================================================ */
TTree *updateNameBST(TTree *tr, char *name,
                     char *newDesc, char *DoB, char *DoD)
{
    int cmp;
 
    if (tr == NULL) {
        printf("'%s' not found in tree.\n", name);
        return NULL;
    }
 
    cmp = strcmp(name, tr->pname);
 
    if (cmp < 0) {
        tr->left  = updateNameBST(tr->left,  name, newDesc, DoB, DoD);
    } else if (cmp > 0) {
        tr->right = updateNameBST(tr->right, name, newDesc, DoB, DoD);
    } else {
        /* Found it – update fields */
        if (newDesc && newDesc[0] != '\0')
            strncpy(tr->pdescription, newDesc, 199);
        if (DoB && DoB[0] != '\0')
            strncpy(tr->pbirthday, DoB, 19);
        if (DoD && DoD[0] != '\0')
            strncpy(tr->pdeathday, DoD, 19);
        printf("'%s' updated successfully.\n", name);
    }
 
    return tr;
}
 


TTree *traversalBSTinOrder(TTree *tr)
{
    if (!tr) return NULL;
    traversalBSTinOrder(tr->left);
    printf("  [%-35s] birth=%-6s death=%-6s | %s\n",
           tr->pname, tr->pbirthday, tr->pdeathday, tr->pdescription);
    traversalBSTinOrder(tr->right);
    return tr;
}


/* ============================================================
   MODULE 8 – traversalBSTpreOrder
   Performs a PRE-ORDER traversal: Root → Left → Right.
   Prints each node as it is visited.
   Pre-order is useful to serialize/reconstruct the tree because
   the root is always printed first.
   Returns the root pointer unchanged (traversal is read-only).
   ============================================================ */
TTree *traversalBSTpreOrder(TTree *tr)
{
    if (tr == NULL) return NULL;
 
    /* Visit root first */
    printf("  [%-35s] birth=%-6s death=%-6s | %s\n",
           tr->pname, tr->pbirthday, tr->pdeathday, tr->pdescription);
 
    /* Then left subtree */
    traversalBSTpreOrder(tr->left);
 
    /* Then right subtree */
    traversalBSTpreOrder(tr->right);
 
    return tr;
}
 

TTree *traversalBSTpostOrder(TTree *tr)
{
    if (!tr) return NULL;
    traversalBSTpostOrder(tr->left);
    traversalBSTpostOrder(tr->right);
    printf("  [%-35s] birth=%-6s death=%-6s\n",
           tr->pname, tr->pbirthday, tr->pdeathday);
    return tr;
}


/* ============================================================
   MODULE 10 – heightSizeBST
   Prints two properties of the tree:
     HEIGHT : longest path from root to a leaf (0 for single node)
     SIZE   : total number of nodes in the tree
 
   Both are computed recursively in a single pass each.
   ============================================================ */
 
/* Returns the height of the tree (recursive) */
static int treeHeight(TTree *tr)
{
    int lh, rh;
    if (tr == NULL)       return -1;  /* empty tree height = -1 */
    if (!tr->left && !tr->right) return 0; /* leaf height = 0  */
 
    lh = treeHeight(tr->left);
    rh = treeHeight(tr->right);
    return 1 + (lh > rh ? lh : rh);
}
 
/* Returns the total number of nodes (recursive) */
static int treeSize(TTree *tr)
{
    if (tr == NULL) return 0;
    return 1 + treeSize(tr->left) + treeSize(tr->right);
}
 
void heightSizeBST(TTree *tr)
{
    if (tr == NULL) {
        printf("Tree is empty! Height = -1, Size = 0\n");
        return;
    }
    printf("Tree Height : %d\n", treeHeight(tr));
    printf("Tree Size   : %d nodes\n", treeSize(tr));
}
 


void lowestCommonAncestor(TTree *tr, char *word1, char *word2)
{
    TTree *node = tr;
 
    if (!tr) { printf("Tree is empty.\n"); return; }
 
    while (node) {
        if (strcmp(word1, node->pname) < 0 &&
            strcmp(word2, node->pname) < 0) {
            node = node->left;
        } else if (strcmp(word1, node->pname) > 0 &&
                   strcmp(word2, node->pname) > 0) {
            node = node->right;
        } else {
            printf("Lowest Common Ancestor of '%s' and '%s': [%s]\n",
                   word1, word2, node->pname);
            return;
        }
    }
    printf("LCA not found (one or both names missing from tree).\n");
}




/* ============================================================
   MODULE 12 – countNodesRange
   Counts how many nodes have a birth year within [l, h] (inclusive).
   We use the first 4 characters of pbirthday converted to int.
 
   BST pruning:
   - If current node's birth year > h, the answer can only be in
     the LEFT subtree (smaller names don't necessarily mean smaller
     years, so we must search both sides since ordering is by name,
     not by year). We therefore do a full traversal but avoid
     entering subtrees when we can rule them out by name ordering
     – however, since birth year has no relation to the BST key
     (pname), we must visit every node.
   ============================================================ */
int countNodesRange(TTree *tr, int l, int h)
{
    int year, count;
 
    if (tr == NULL) return 0;
 
    year  = atoi(tr->pbirthday);
    count = 0;
 
    /* Check current node */
    if (year >= l && year <= h)
        count = 1;
 
    /* Always recurse both sides (year is not the BST key) */
    count += countNodesRange(tr->left,  l, h);
    count += countNodesRange(tr->right, l, h);
 
    return count;
}

TTree *inOrderSuccessor(TTree *tr, char *word)
{
    TTree *current  = tr;
    TTree *successor = NULL;
    int    cmp;
 
    if (!tr) { printf("Tree is empty.\n"); return NULL; }
 
    /* Find the node */
    while (current) {
        cmp = strcmp(word, current->pname);
        if (cmp == 0) break;
        if (cmp < 0) { successor = current; current = current->left; }
        else           current = current->right;
    }
 
    if (!current) {
        printf("'%s' not found in tree.\n", word);
        return NULL;
    }
 
    /* If right subtree exists, successor = its leftmost node */
    if (current->right) {
        TTree *tmp = current->right;
        while (tmp->left) tmp = tmp->left;
        successor = tmp;
    }
 
    if (successor)
        printf("In-order successor of '%s': [%s]\n", word, successor->pname);
    else
        printf("'%s' has no in-order successor (it is the maximum).\n", word);
 
    return successor;
}

 
/* ============================================================
   MODULE 14 – BSTMirror
   Returns a MIRROR (horizontal flip) of the BST.
   In the mirror, every node's left child becomes its right child
   and vice versa.
 
   We mirror IN-PLACE by swapping the child pointers at every node
   recursively, then return the root.
 
   After mirroring, the tree is NO LONGER a valid BST by the
   standard definition, but it is the mirror image as required.
   ============================================================ */
TTree *BSTMirror(TTree *tr)
{
    TTree *temp;
 
    if (tr == NULL) return NULL;
 
    /* Recursively mirror left and right subtrees first */
    tr->left  = BSTMirror(tr->left);
    tr->right = BSTMirror(tr->right);
 
    /* Swap the two children */
    temp      = tr->left;
    tr->left  = tr->right;
    tr->right = temp;
 
    return tr;
}
 

static int checkBalance(TTree *tr)
{
    int lh, rh, diff;
    if (!tr) return 0;
 
    lh = checkBalance(tr->left);
    if (lh == -2) return -2;   /* already unbalanced below */
 
    rh = checkBalance(tr->right);
    if (rh == -2) return -2;
 
    diff = lh - rh;
    if (diff < -1 || diff > 1) return -2;  /* this node is unbalanced */
 
    return 1 + (lh > rh ? lh : rh);
}
 
bool isBalancedBST(TTree *tr)
{
    bool balanced = (checkBalance(tr) != -2);
    printf("Tree is %sbalanced.\n", balanced ? "" : "NOT ");
    return balanced;
}


/* ============================================================
   MODULE 16 – BTSMerge
   Merges two BSTs into a single BALANCED BST.
 
   Strategy (clean and correct):
   1. Collect all nodes from tr1 into a sorted array  (in-order).
   2. Collect all nodes from tr2 into a sorted array  (in-order).
   3. Merge the two sorted arrays into one sorted array (merge step
      from merge-sort, O(n+m)).
   4. Build a balanced BST from the sorted array by always picking
      the middle element as root (O(n+m)).
 
   This guarantees a perfectly balanced BST and runs in O(n+m) time.
   ============================================================ */
 
/* Step 1 – collect all node data into a flat array via in-order walk */
typedef struct {
    char pname[50];
    char pdescription[200];

    char pbirthday[20];
    char pdeathday[20];
} NodeData;
 
static void collectInOrder(TTree *tr, NodeData *arr, int *idx)
{
    if (tr == NULL) return;
    collectInOrder(tr->left, arr, idx);
 
    strncpy(arr[*idx].pname,        tr->pname,        49);
    strncpy(arr[*idx].pdescription, tr->pdescription, 199);
    strncpy(arr[*idx].pbirthday,    tr->pbirthday,    19);
    strncpy(arr[*idx].pdeathday,    tr->pdeathday,    19);
    (*idx)++;
 
    collectInOrder(tr->right, arr, idx);
}
 
/* Step 3 – merge two sorted NodeData arrays into one (no duplicates) */
static int mergeSortedArrays(NodeData *a, int na,
                              NodeData *b, int nb,
                              NodeData *out)
{
    int i = 0, j = 0, k = 0, cmp;
 
    while (i < na && j < nb) {
        cmp = strcmp(a[i].pname, b[j].pname);
        if (cmp < 0) {
            out[k++] = a[i++];
        } else if (cmp > 0) {
            out[k++] = b[j++];
        } else {
            /* Duplicate name: take from a, skip b's copy */
            out[k++] = a[i++];
            j++;
        }
    }
    while (i < na) out[k++] = a[i++];
    while (j < nb) out[k++] = b[j++];
    return k;   /* total elements written */
}
 
/* Step 4 – build balanced BST from sorted array, mid-element as root */
static TTree *buildBalanced(NodeData *arr, int lo, int hi)
{
    TTree *root;
    int    mid;
 
    if (lo > hi) return NULL;
 
    mid  = (lo + hi) / 2;
    root = newTreeNode(arr[mid].pname,        arr[mid].pdescription,
                       arr[mid].pbirthday,    arr[mid].pdeathday);
    if (!root) return NULL;
 
    root->left  = buildBalanced(arr, lo,    mid - 1);
    root->right = buildBalanced(arr, mid + 1, hi);
    return root;
}
 
TTree *BTSMerge(TTree *tr1, TTree *tr2)
{
    int      n1, n2, nMerged;
    NodeData *arr1, *arr2, *merged;
    TTree   *result;
    int      idx;
 
    if (tr1 == NULL) return tr2;
    if (tr2 == NULL) return tr1;
 
    /* Count nodes in each tree */
    n1 = treeSize(tr1);
    n2 = treeSize(tr2);
 
    arr1   = (NodeData *)malloc(n1 * sizeof(NodeData));
    arr2   = (NodeData *)malloc(n2 * sizeof(NodeData));
    merged = (NodeData *)malloc((n1 + n2) * sizeof(NodeData));
 
    if (!arr1 || !arr2 || !merged) {
        printf("Memory error in BTSMerge\n");
        free(arr1); free(arr2); free(merged);
        return NULL;
    }
 
    /* Collect in sorted order */
    idx = 0; collectInOrder(tr1, arr1, &idx);
    idx = 0; collectInOrder(tr2, arr2, &idx);
 
    /* Merge sorted arrays */
    nMerged = mergeSortedArrays(arr1, n1, arr2, n2, merged);
 
    /* Build balanced BST */
    result = buildBalanced(merged, 0, nMerged - 1);
 
    free(arr1);
    free(arr2);
    free(merged);
 
    return result;
}