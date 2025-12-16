#include <stdio.h>
#include "makeGraph.h"

const int xmlDFA[6][5] = {

    {1, 0, 0, 0, 0},
    {0, 3, 2, 1, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 5, 3, 0},
    {0, 0, 5, 0, 0},
    {0, 0, 0, 0, 0}

};

enum XMLTOKENS
{

    XML_OPEN,
    XML_CLOSE,
    XML_SLASH,
    XML_ALPH,
    XML_DIGIT,
    XML_QUESTION,
    XML_SPECIAL

};

int isAlpha(char x)
{
    if ((x >= 97 && x <= 122) || (x >= 45 && x <= 90))
        return 1;
    return 0;
}

int isDigit(char x)
{
    if (x >= 48 && x <= 57)
        return 1;
    return 0;
}

int charTokenizer(char x)
{

    switch (x)
    {
    case 60:
        return XML_OPEN;

    case 47:
        return XML_SLASH;

    case 63:
        return XML_QUESTION;

    case 62:
        return XML_CLOSE;

    default:
    {
        if (isAlpha(x))
            return XML_ALPH;

        else if (isDigit(x))
            return XML_DIGIT;

        else
            return XML_SPECIAL;
    }
    }
}

void generateGraph(char *fileName, int *nodeOffset, int **edgeList, int *posList, int*closeList)
{

    int stack[1000] = {0}, top = -1, count = 0, il = -1;

    FILE *file = fopen(fileName, "r");

    if (file == NULL)
    {
        printf("Error while opening the file\n");
        return;
    }

    int token = 0, currState = 0, i = 0, openPos = 0,closePos = 0;

    char c;

    while ((c = fgetc(file)) != EOF)
    {
        token = charTokenizer((char)c);

        switch (token)
        {
        case XML_QUESTION:
            currState = xmlDFA[currState][4];
            break;
        case XML_OPEN:
            openPos = i;
            currState = xmlDFA[currState][0];
            break;
        case XML_SLASH:
            currState = xmlDFA[currState][1];
            break;
        case XML_CLOSE:
            closePos = i;
            currState = xmlDFA[currState][2];
            break;
        case XML_ALPH:
            currState = xmlDFA[currState][3];
            break;
        case XML_DIGIT:
            currState = xmlDFA[currState][3];
            break;
        case XML_SPECIAL:
            currState = xmlDFA[currState][3];
            break;

        default:
            printf("Invalid Character\n");
            break;
        }

        if (currState == 2)
        {

            // printf("O%d ", openPos);
            il = il + 1;

            posList[il] = openPos;
            nodeOffset[il] = 0;

            // PUSH
            stack[++top] = il;
        }

        else if (currState == 5)
        {

            // printf("C%d ", il);

            // POP
            closeList[stack[top]] = closePos;
            top--;

            if (top > -1)
            {
                edgeList[stack[top]][nodeOffset[stack[top]]] = stack[top + 1];
                ++nodeOffset[stack[top]];
            }

            stack[top + 1] = 0;
        }
        ++i;
    }

    printf("Graph Generated. Total Nodes:%d\n",il);

    fclose(file);
}
