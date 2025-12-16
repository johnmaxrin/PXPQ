#include <stdio.h>


int xmlDFA[6][4] = {

    {1, 0, 0, 0},
    {0, 3, 2, 1},
    {0, 0, 0, 0},
    {0, 0, 5, 3},
    {0, 0, 5, 0},
    {0, 0, 0, 0}

};

enum XMLTOKENS
{

    XML_OPEN,
    XML_CLOSE,
    XML_SLASH,
    XML_ALPH,
    XML_DIGIT,
    XML_SPECIAL

};

int isAlpha(char x)
{
    if((x >=97 && x<=122) || (x>=45 && x<=90))
        return 1;
    return 0;
}

int isDigit(char x)
{   
    if(x>=48 && x<=57)
        return 1;
    return 0;
}



int charTokenizer(char x)
{

    printf("%c",x);
    switch (x)
    {
    case 60:
        return XML_OPEN;
    
    case 47:
        return XML_SLASH;
    
    case 62:
        return XML_CLOSE;

    default:
        {
            if(isAlpha(x))
                return XML_ALPH;

            else if(isDigit(x)) 
                return XML_DIGIT;  
            
            else 
                return XML_SPECIAL;
        }
    }
}



int main(int argc, char **argv)
{

    if (argc < 2)
    {
        printf("File missing\n");
        return 0;
    }

    FILE *file = fopen(argv[1], "r");



    if (!file)
        printf("Error openning %s\n", argv[1]);

    char buffer[50];
    int i = 0,token = 0, currState = 0;
    while (fscanf(file, "%s>", buffer) != EOF)
    {
       

        i = 0;
        currState = 0;
        while (buffer[i] != '\0')
        {

            token = charTokenizer(buffer[i]);

            switch (token)
            {
            case XML_OPEN:
                currState = xmlDFA[currState][0];                
                break;
            case XML_SLASH:
                currState = xmlDFA[currState][1];
                break;
            case XML_CLOSE:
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

            ++i;
        }

        printf(" %d\n",currState);
    }
    return 0;
}












