#include <stdio.h>
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <string.h>
#include "../autoregex/includes/regexapi.h"
#include <time.h>
#include <omp.h>

#define STATCKSIZE 5000
const char DELIMITER = '/';


typedef struct StackItem
{
    xmlNode *node;
    int index;
    int i;
} StackItem;

typedef struct Stack
{
    StackItem items[STATCKSIZE];
    int top;
} Stack;

typedef struct QueryStruct
{
    char path[10][20];
    int count;
    int progress[10];
} QueryStruct;

// Shared variable
QueryStruct **queries;
xmlDoc *doc = NULL;
xmlNode *root_element = NULL;

void init_stack(Stack *stack)
{
    stack->top = -1;
}

void push(Stack *stack, xmlNode *node, int index, int i)
{
    if (stack->top < STATCKSIZE - 1)
    {
        ++stack->top;
        stack->items[stack->top].node = node;
        stack->items[stack->top].index = index;
        stack->items[stack->top].i = i;
    }
    else
        printf("Stack Overflow\n");
}

StackItem pop(Stack *stack)
{
    StackItem item;
    if (stack->top >= 0)
    {
        item = stack->items[stack->top];
        --stack->top;
    }
    else
    {
        printf("Stack underflow\n");
        item.node = NULL;
        item.index = -1;
        item.i = -1;
    }

    return item;
}

//////////////////// QUERY PARSER ///////////////////////////////////
// As the function says, to parse the query to atomic components.
void parseQuery(char *query, struct QueryStruct *parsedQuery)
{
    int pointer = 0;

    int parsedPointer = 0, pathCount = 0;

    if (query[pointer] == DELIMITER)
        ++pointer;

    
    while (query[pointer] != '\0')
    {
        for (pointer; query[pointer] != DELIMITER && query[pointer] != '\0'; ++pointer)
        	parsedQuery->path[parsedQuery->count][parsedPointer++] = query[pointer];
		//parsedValue[parsedPointer++] = query[pointer];

        parsedQuery->path[parsedQuery->count++][parsedPointer] = '\0';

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
        queries[i]->count = 0;
        parseQuery(queriesFromFile[i], queries[i]);
    }

    return count;
}
///////////////////////////////// QUERY PARSER END //////////////////////////

//////////////////////////////// PARALLEL EXECUTION ////////////////////////
///////////////////////////

void print_element_names_parallel(xmlNode *root, int index, int i, Cache *cache)
{

    Stack stack;
    init_stack(&stack);

    if (!root)
    {
        printf("Invalid Root\n");
        return;
    }

    push(&stack, root, index, i);

    while (stack.top >= 0)
    {
        StackItem current = pop(&stack);
        xmlNode *currNode = current.node;
        int currentIndex = current.index;
        int currentI = current.i;

        while (currNode)
        {
            char *currNodeName = (char *)malloc(sizeof(char) * 20);
            strcpy(currNodeName, currNode->name);
	
            //#pragma omp critical
            if ((currentI + 1 == queries[currentIndex]->count) && regexapi(queries[currentIndex]->path[currentI], currNodeName, cache))
            {

                //printf("%s\n", xmlNodeGetContent(currNode));
            }

            else if (currNode->type == XML_ELEMENT_NODE && regexapi(queries[currentIndex]->path[currentI], currNodeName, cache))
                push(&stack, currNode->children, currentIndex, currentI + 1);

            currNode = currNode->next;
            free(currNodeName);
        }
    }
}

////////////////////////////// END OF PARALLEL EXECUTION () ///////////////


int main(int argc, char **argv)
{

    if (argc != 3)
        return (1);

    double itime, ftime, exec_time;

    LIBXML_TEST_VERSION
    doc = xmlReadFile(argv[1], NULL, 0);
    if (doc == NULL)
    {
        printf("error: could not parse file %s\n", argv[1]);
    }
    root_element = xmlDocGetRootElement(doc);
    parseQueryFile(argv[2]);


    itime = omp_get_wtime();

    #pragma omp parallel num_threads(16)
    {
        Cache *cache;
        if (!cache)
        {
            cache = (Cache *)malloc(sizeof(Cache));
            cache->size = 0;
	    cache->hit = 0;
            cache->miss = 0;
        }

        #pragma omp for
        for (int i = 0; i < 1000; ++i)
        {
		print_element_names_parallel(root_element, i%10, 0, cache);
	}	
    printf("Total Hit: %d\n", cache->hit);
    printf("Total Miss: %d\n", cache->miss);

    }
    ftime = omp_get_wtime();
    exec_time = ftime - itime;

    printf("Time taken: %f Seconds\n", exec_time);
        xmlFreeDoc(doc);
    xmlCleanupParser();

    return 0;
}
