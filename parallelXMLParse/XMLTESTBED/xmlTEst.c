#include <stdio.h>
#include <string.h>
#include <libxml/parser.h>
#include <libxml/tree.h>

int main(int argc, char *argv[])
{

    xmlInitParser();

    xmlDocPtr rootDoc = xmlNewDoc(BAD_CAST "1.0");
    xmlNodePtr rootNode = xmlNewNode(NULL, BAD_CAST "root");
    xmlDocSetRootElement(rootDoc, rootNode);

    char *data = "<open><Hi>hello</Hi></open>";
    xmlNodePtr newNode; 

    xmlParseInNodeContext(rootNode,data,strlen(data),0,&newNode);
    xmlAddChild(rootNode,newNode);


    xmlSaveFormatFile("output.xml", rootDoc, 1);
    xmlFreeDoc(newNode->doc);

    return 0;
}