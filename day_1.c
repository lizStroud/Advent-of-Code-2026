#include <stdio.h>
#include <stdlib.h>

// --- simple hashtable ---

// Source - https://stackoverflow.com/a/4384446
// Posted by Vijay Mathew, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-09, License - CC BY-SA 3.0

struct nlist { /* table entry: */
    struct nlist *next; /* next entry in chain */
    int name; /* defined name */
    int defn; /* replacement text */
};

#define HASHSIZE 101
static struct nlist *hashtab[HASHSIZE]; /* pointer table */

/* hash: form hash value for int s */
unsigned hash(int s)
{
    return (unsigned)s % HASHSIZE;
}

/* lookup: look for s in hashtab */
struct nlist *lookup(int s)
{
    struct nlist *np;
    for (np = hashtab[hash(s)]; np != NULL; np = np->next)
        if (s == np->name)
          return np; /* found */
    return NULL; /* not found */
}

/* install: put (name, defn) in hashtab */
struct nlist *install(int name, int defn)
{
    struct nlist *np;
    unsigned hashval;
    if ((np = lookup(name)) == 0) { /* new entry */
        np = (struct nlist *) malloc(sizeof(*np));
        if (np == NULL)
          return NULL;
        np->name = name;
        hashval = hash(name);
        np->next = hashtab[hashval];
        hashtab[hashval] = np;
    }
    np->defn = defn;
    return np;
}


int main(void) {
    FILE *fptr;
    fptr = fopen("input.txt", "r");
    if (fptr == NULL) {
        perror("input.txt");
        return 1;
    }
    

    /* parse the list and count*/
    int num;
    struct nlist *np;

    while(fscanf(fptr, "%d", &num) == 1) 
    {
        np = lookup(num);
        install(num, 
            np ? np -> defn + 1 : 1);
    }

    /* find the three highest counts*/
    struct nlist none = { .name = 0, .defn = 0, .next = NULL};
    struct nlist low_none = { .name = 0, .defn = 10000, .next = NULL};
    struct nlist *first = &none, *second = &none, *third = &none;
    struct nlist *first_least = 
        &low_none, *second_least = &low_none, *third_least = &low_none;

    for (int i =0; i< HASHSIZE; i++)
    {
        for (np = hashtab[hash(i)]; np != NULL; np = np->next)
        {
            if (np->defn > first->defn) 
            {
                third = second;
                second = first;
                first = np;
            } 
            else if (np->defn > second->defn) 
            {
                third = second;
                second = np;
            } 
            else if (np->defn > third->defn) 
            {
                third = np;
            }

            /* second star: find the least common numbers*/
            
            if (np->defn < first_least->defn) 
            {
                third_least = second_least;
                second_least = first_least;
                first_least = np;
            } 
            else if (np->defn < second_least->defn) 
            {
                third_least = second_least;
                second_least = np;
            } 
            else if (np->defn < third_least->defn) 
            {
                third_least = np;
            }
        }
    }
    printf("highest: %d %d %d\n %d\n lowest: %d %d %d\n %d\n", 
        first->name, second->name, third->name,
        first->name*second->name*third->name,
        first_least->name, second_least->name, third_least->name,
        first_least->name * second_least->name * third_least->name);

    fclose(fptr);
    return 0;
}