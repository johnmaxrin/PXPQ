#include <stdio.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <libxml/parser.h>
#include <libxml/tree.h>

#include "../autoregex/includes/regexapi.h"

// Query Structure
struct QueryStruct
{
    char path[10][20];
    int count;
    int progress[10];
};

void *test(void *);
void genXMLDoc(char *filename, xmlDoc *ptr);
void printEle(xmlNode *a_node);
void parseQuery(char *query, struct QueryStruct *);
void executeQuery(xmlNode *parent, int index, int i);
bool xmlstrcmp(const xmlChar *a, const xmlChar *b);
int currentParent(int *array);
void addResult(char **resultList, int currentSize, int capacity, const char *result);
void freeResultList(int size);
int parseQueryFile(const char *filename);

// Globals
const char DELIMITER = '/';
struct QueryStruct **queries;

// Clock Starts
double tt;
clock_t t;

// For Result Array
char **resultList = NULL;
int currentSize = 0;
int capacity = 5; // Initial Capacity
// End for Result Array

void printEle(xmlNode *a_node)
{
    xmlNode *cur_node = NULL;

    for (cur_node = a_node; cur_node; cur_node = cur_node->next)
    {

        if (cur_node->type == XML_ELEMENT_NODE)
        {
            printf("node type: Element, name: %s, Content: %s\n", cur_node->name, xmlNodeGetContent(cur_node));
        }

        printEle(cur_node->children);
    }
}

void executeQuery(xmlNode *parent, int index, int i)
{

    xmlNode *currNode = parent->children;
    char *currNodename;


    while (currNode)
    {

        currNodename = (char *)malloc(sizeof(char) * 20);
        strcpy(currNodename, currNode->name);
        //printf("%s %s\n", currNodename, currNode->name);

        if ((i + 1 == queries[index]->count) && regexapi(queries[index]->path[i], currNodename))
        {   
            // Clock Ends
            t = clock() - t;
            tt += ((double)t) / CLOCKS_PER_SEC;
            // Clock ends.

            // File operation
            //printf("%s\n", xmlNodeGetContent(currNode));
            
            t = clock();

        }
        // addResult(resultList, currentSize, capacity, xmlNodeGetContent(currNode));

        // printf("%s\n", xmlNodeGetContent(currNode));

        else if (currNode->type == XML_ELEMENT_NODE && regexapi(queries[index]->path[i], currNodename))
            executeQuery(currNode, index, i + 1);

        currNode = currNode->next;
        free(currNodename);
    }
}

void addResult(char **resultList, int currentSize, int capacity, const char *result)
{
    if (currentSize >= capacity)
    {
        capacity *= 2;
        resultList = realloc(resultList, capacity * sizeof(char *));
        if (resultList == NULL)
        {
            fprintf(stderr, "Memory allocoation error\n");
            exit(1);
        }
    }

    (resultList[currentSize]) = (char *)malloc(sizeof(char) * 20);
    if ((resultList[currentSize]) == NULL)
    {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    // printf("%s\n",result);
    strcpy(resultList[currentSize], result);

    ++(currentSize);
}

void freeResultList(int size)
{
    for (int i = 0; i < size; ++i)
        free(resultList[i]);
    free(resultList);
}

int currentParent(int *array)
{
    int i = 0;
    for (i; i == 0; ++i)
        ;

    printf("Progress is %d", i);
    return i;
}

bool xmlstrcmp(const xmlChar *a, const xmlChar *b)
{
    while (*a != '\0' && *b != '\0')
    {
        if (*a != *b)
        {
            return 0; // Strings are different
        }
        a++;
        b++;
    }

    return (*a == '\0' && *b == '\0') ? 1 : 0;
}

// As the function says, to parse the query to atomic components.
void parseQuery(char *query, struct QueryStruct *parsedQuery)
{
    int pointer = 0;

    char parsedValue[20];
    int parsedPointer = 0, pathCount = 0;

    if (query[pointer] == DELIMITER)
        ++pointer;

    while (query[pointer] != '\0')
    {
        for (pointer; query[pointer] != DELIMITER && query[pointer] != '\0'; ++pointer)
            parsedValue[parsedPointer++] = query[pointer];

        strcpy(parsedQuery->path[parsedQuery->count++], parsedValue);

        memset(parsedValue, '\0', sizeof(parsedValue));
        parsedPointer = 0;

        if (query[pointer] != '\0')
            ++pointer;
    }
}

int parseQueryFile(const char *filename)
{
    FILE *file;

    char queriesFromFile[100][100];
    int count = 0;

    file = fopen(filename, "r");

    char ch;

    while (!feof(file))
        fscanf(file, "%s\n", queriesFromFile[count++]);

    queries = (struct QueryStruct **)malloc(sizeof(struct QueryStruct *) * count);

    for (int i = 0; i < count; ++i)
    {
        queries[i] = (struct QueryStruct *)malloc(sizeof(struct QueryStruct));
        parseQuery(queriesFromFile[i], queries[i]);
    }

    return count;
}

int main(int argc, char **argv)
{

    // End for Result array

    xmlDoc *doc; /* the resulting document tree */
    doc = (xmlDoc *)malloc(sizeof(xmlDoc));


    if (argc != 3)
    {
        printf("[Error] Usage %s <XML FILE NAME> <QUERY FILE NAME>\n", argv[0]);
        return 0;
    }

    // pthread_t workers[4];

    doc = xmlReadFile(argv[1], NULL, 0);
    if (doc == NULL)
        printf("error: could not parse file %s\n", argv[1]);

    int queryCount = parseQueryFile(argv[2]);
    xmlNode *parent = xmlDocGetRootElement(doc);



    printf("%d\n",queryCount);
    

    /*for(int i=0; i<queryCount; ++i)
    {
        printf("Query %d\n",i);
        
        printf("Query Path\n");
        for(int j=0; j<10; ++j)
        {
            printf("%s/",queries[i]->path[j]);
        }
        printf("\n");

        printf("Count: %d\nProgress", queries[i]->count);


        for(int k=0; k<10; ++k)
            printf("%d ",queries[i]->progress[k]);
        
        printf("\n\n");

    }*/



    for (int i = 3; i < 10; ++i)
    {

        // For Result array
        // resultList = (char **)malloc(capacity * sizeof(char *));
        // if (resultList == NULL)
        //{
        //    fprintf(stderr, "Memory allocation error\n");
        //    return 0;
        //}

        t = clock();
        // Clock Starts

        printf("%d\n",i);
        executeQuery(parent, i, 0);
        // Clock Ends
        t = clock() - t;
        tt += ((double)t) / CLOCKS_PER_SEC;
        // Clock ends.

        // for (int i = 0; i < capacity; ++i)
        //     free(resultList[i]);
        // free(resultList);
    }

    /*    for (int i = 0; i < 3; ++i)
        {
            // j = 0;
            executeQuery(parent, queries[i], 0);
            free(result);
        }

        // parseQuery(argv[2], pq);

        // Use the query and XML Doc

        /******/

    // Multi - Core
    /*    for(int i=0; i<4; ++i)
            pthread_create(&workers[i], NULL, test, NULL);


        for(int i=0; i<4; ++i)
            pthread_join(workers[i], NULL);
    */

    xmlFreeDoc(doc);

    printf("\n\nTime taken:%f Seconds\n", tt);
    return 0;
}
