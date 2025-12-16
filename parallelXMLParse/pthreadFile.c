
#include "pthreadFile.h"

pthread_barrier_t barrier;
pthread_mutex_t startMute;
State threadFinalState[PROCNUM];
Start start;

void addtoStart(int i, int offset, int id)
{
    StartVector *newVector = (StartVector *)malloc(sizeof(StartVector));
    newVector->data = i + offset;
    newVector->nextVector = NULL;

    pthread_mutex_lock(&startMute);
    // Critical Section
    ++start.count;
    if (start.head == NULL)
    {
        start.head = newVector;
        start.current = newVector;
    }
    else
    {
        start.current->nextVector = newVector;
        start.current = newVector;
    }

    pthread_mutex_unlock(&startMute);
}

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

void *threadFunc(void *arg)
{   
    int firstOpen = -1;

    Meta *data = (Meta *)arg;
    int currentState;
    FILE *file = fopen(data->fileName, "r");
    fseek(file, data->startPos, SEEK_SET);
    char fileData[1500];
    fread(&fileData, data->totalByte, 1, file);

    int i = 0, token = 0, currState, openpos = 0;

    while (fileData[i] != '\0')
    {
        token = charTokenizer(fileData[i]);

        switch (token)
        {
        case XML_OPEN:
            openpos = i;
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

        if (currState == 2)
        {
            if(firstOpen == -1)
                firstOpen = openpos;
               
            addtoStart(openpos, data->startPos,data->threadId+1);
        }
        ++i;
    }

    data->state = currState;

    threadFinalState[data->threadId].openpos = openpos;
    threadFinalState[data->threadId].state = currState;
    threadFinalState[data->threadId].firstopen = firstOpen;
    threadFinalState[data->threadId].startpos = data->startPos;

    if (data->threadId != 0)
    {
        while (threadFinalState[data->threadId - 1].state == -1)
        {
        }

        currState = threadFinalState[data->threadId - 1].state;

        int oldPos = openpos;
        i = 0, openpos = threadFinalState[data->threadId - 1].openpos;


        while (fileData[i] != '\0' && i <= firstOpen)
        {
            token = charTokenizer(fileData[i]);

            switch (token)
            {
            case XML_OPEN:
                //openpos = i;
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

            if (currState == 2)
                addtoStart(openpos,threadFinalState[data->threadId-1].startpos,data->threadId);

            ++i;
        }
    }


    // pthread_barrier_wait(&barrier);

    // printf("[%d]%d ",data->threadId, currState);

    fclose(file);
    return NULL;
}

int main(int argc, char **argv)
{
    pthread_t threads[PROCNUM];
    Meta metaData[PROCNUM];

    start.count = 0;
    start.head = NULL;

    FILE *file = fopen(argv[1], "r");
    fseek(file, 0L, SEEK_END);
    long size = ftell(file);
    rewind(file);
    fclose(file);

    int extra = size % PROCNUM;

    for (int i = 0; i < PROCNUM; ++i)
    {
        metaData[i].fileName = argv[1];
        metaData[i].startPos = i * (size / PROCNUM);
        metaData[i].totalByte = size / PROCNUM;
        metaData[i].threadId = i;

        if (i + 1 == PROCNUM)
            metaData[i].totalByte += extra;

    }

    pthread_mutex_init(&startMute, NULL);
    pthread_barrier_init(&barrier, NULL, PROCNUM);

    for (int i = 0; i < PROCNUM; ++i)
    {
        threadFinalState[i].state = -1;
        threadFinalState[i].openpos = 0;
        pthread_create(&threads[i], NULL, threadFunc, &metaData[i]);
    }

    for (int i = 0; i < 4; ++i)
        pthread_join(threads[i], NULL);

    // Got the skeleton // 

    StartVector *temp;
    temp = start.head;

    printf("Count: %d\n",start.count);

    start.head = sortList(temp);
    // Done with the Sorting. 

    temp = start.head;
    while(temp != NULL)
    {
        printf("%d-",temp->data);
        temp = temp->nextVector;
    }

    printf("\n");
    // LIB XML FUNCTIONS
    xmlParserCtxt ctxt;
    dynamicWork(start.head,argv[1]);

    return 0;
}


// Use dynamic-work sharing here. 
void dynamicWork(StartVector *head, char *filename)
{
    pthread_t dynThreads[5];

    StartVector *temp = head;
    while (temp != NULL && temp->nextVector != NULL)
    {
        sentWork(temp->data, temp->nextVector->data - temp->data, filename);   
        temp = temp->nextVector;     
    }
    
}


void sentWork(int position,int size, char *filename)
{
    FILE *file = fopen(filename,"r");
    char data[size];

    fseek(file,position,SEEK_SET);
    fread(data,1,size,file);
    data[size] = '\0';

    // USE DATA FOR PARSING
    xmlParserCtxtPtr ctxt;
    xmlDocPtr doc;

    doc = xmlReadMemory(data,size,NULL,NULL,0);

    //doc = xmlParseInNodeContext()
    //printf("%s\n",doc->children->name);

}
