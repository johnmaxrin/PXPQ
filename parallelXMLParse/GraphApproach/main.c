#include <stdio.h>
#include <stdlib.h>
#include<libxml/parser.h>
#include<libxml/tree.h>
#include "makeGraph.h"

void readXml(int, int, char *);

int main(int argc, char **argv)
{
    int nodeOffset[1000] = {0}, **edgeList, posList[1000] = {0}, closeList[1000];

    edgeList = (int **)malloc(sizeof(int *) * 1000);
    for(int i=0; i<1000; ++i)
        edgeList[i] = (int *)malloc(sizeof(int) * 1000);


    generateGraph(argv[1], nodeOffset, edgeList, posList,closeList);

    readXml(posList[edgeList[0][0]],posList[edgeList[0][1]],argv[1]);

    printf("Node List\n");
    for (int i = 0; i < 356; ++i)
         printf("%d ", nodeOffset[i]);

     printf("\nPos List\n");
     for (int i = 0; i < 356; ++i)
         printf("%d ", posList[i]);

    printf("\nClose List\n");
     for (int i = 0; i < 356; ++i)
         printf("%d ", closeList[i]);

     printf("\n\nEdge List");
     for (int i = 0; i < 360; ++i)
     {
         printf("\n");
         for (int j = 0; j < 30; ++j)
             printf("%d ", edgeList[i][j]);
     }


    return 0;
}

void readXml(int pos1, int pos2, char *fileName)
{
    FILE *file = fopen(fileName,"r");
    fseek(file,pos1,SEEK_SET);
    char data[pos2-pos1];

    fread(data,1,pos2-pos1,file);
    data[pos2-pos1] = '\0';
    //printf("%s",data);

    xmlDocPtr doc;
    xmlParserCtxtPtr ctxt;

    

    doc = xmlParseMemory(data,pos2-pos1);

    printf("%s\n",doc->children->name);

}