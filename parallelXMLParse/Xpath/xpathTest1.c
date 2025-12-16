#include<stdio.h>
#include<libxml/parser.h>
#include<libxml/xpath.h>


int main()
{

    xmlDocPtr doc;
    xmlXPathContextPtr xpathCtx;
    xmlXPathObjectPtr xpathObj;

    doc = xmlReadFile("test3.xml",NULL,0);

    xpathCtx = xmlXPathNewContext(doc);

    xpathObj = xmlXPathEvalExpression(BAD_CAST "//Customer/Phone",xpathCtx);

    if(xpathObj)
    {
        printf("Something in here\n");

        for(int i=0; i<xpathObj->nodesetval->nodeNr; ++i)
        {
            xmlNodePtr node = xpathObj->nodesetval->nodeTab[i];
            printf("Phone: %s\n",xmlNodeGetContent(node));
        }
    }
    else
    {
        printf("Nothing Inside\n");
    }

    return 0;
}