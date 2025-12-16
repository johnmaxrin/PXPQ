#include<stdio.h>
#include<regex.h>
#include <libxml/parser.h>
#include <libxml/tree.h>
#include <string.h>

xmlDoc *doc = NULL;
xmlNode *root_element = NULL;

//////////////////////////////// PARALLEL EXECUTION ////////////////////////
///////////////////////////

void print_element_names_parallel(xmlNode *root, int index, int i, Cache *cache)
{


    if (!root)
    {
        printf("Invalid Root\n");
        return;
    }


        xmlNode *currNode = root;
        int currentIndex = 0;
        int currentI = 0;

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

////////////////////////////// END OF PARALLEL EXECUTION () ///////////////





int match(){

    regex_t regex; 
    int returnval = regcomp(&regex, "ice",0);
    returnval = regexec(&regex, "cream", 0, NULL, 0);
    return returnval;
}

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

    
    ftime = omp_get_wtime();
    exec_time = ftime - itime;

    printf("Time taken: %f Seconds\n", exec_time);

    xmlFreeDoc(doc);
    xmlCleanupParser();

    return 0;
}
