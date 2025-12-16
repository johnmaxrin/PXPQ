#include <stdio.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <libxml/xpathInternals.h>
#include <omp.h>

void print_xpath_nodes(xmlNodeSetPtr nodes, FILE *output)
{
    for (int i = 0; i < nodes->nodeNr; i++)
    {
        xmlNodePtr cur = nodes->nodeTab[i];
        if (cur->type == XML_ELEMENT_NODE)
        {
            xmlChar *id = xmlNodeGetContent(cur);
            if (id)
            {
                printf("%s\n", id);
            }
            xmlFree(id);
        }
    }
}

void execute_query(xmlDocPtr doc, const char *xpathExpr)
{
    xmlXPathContextPtr xpathCtx = xmlXPathNewContext(doc);
    if (xpathCtx == NULL)
    {
        fprintf(stderr, "Failed to create XPath context\n");
        return;
    }

    xmlXPathObjectPtr xpathObj = xmlXPathEvalExpression((const xmlChar *)xpathExpr, xpathCtx);
    if (xpathObj == NULL)
    {
        fprintf(stderr, "Failed to evaluate XPath expression: %s\n", xpathExpr);
        xmlXPathFreeContext(xpathCtx);
        return;
    }

    xmlNodeSetPtr nodes = xpathObj->nodesetval;
    if (nodes != NULL)
    {
        print_xpath_nodes(nodes, stdout);
    }
    else
    {
        fprintf(stdout, "No results found for query: %s\n", xpathExpr);
    }

    xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);
}

int main(int argc, char **argv)
{

    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <xml_file> \"Query\"\n", argv[0]);
        return -1;
    }

    const char *filename = argv[1];
    const char **queries = (const char **)(argv + 2);
    xmlDocPtr doc = xmlParseFile(filename);
    if (doc == NULL)
    {
        fprintf(stderr, "Failed to parse XML file %s\n", filename);
        return -1;
    }

    if (doc == NULL)
    {
        fprintf(stderr, "Failed to parse XML\n");
        return -1;
    }

    printf("%s\n", queries[0]);

    // /datasets#/dataset#/reference#/source#/other#/author#/lasName#

    double start_time = omp_get_wtime();

#pragma omp parallel for num_threads(64)
    for (int i = 0; i < 10000; ++i)
        execute_query(doc, queries[0]);

    double end_time = omp_get_wtime();

    double elapsed_time = end_time - start_time;
    printf("Execution time: %f seconds\n", elapsed_time);

    xmlFreeDoc(doc);
    xmlCleanupParser();

    return 0;
}
