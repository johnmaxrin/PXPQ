#include<pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <libxml/parser.h>
#include <libxml/tree.h>

#include "pthreadFile2.h"

#ifndef PTHREAD_1
#define PTHREAD_1


#define PROCNUM 4



typedef struct Metadata
{

    int startPos;
    int threadId;
    int totalByte;
    char *fileName;
    int state;

} Meta;

typedef struct State
{
    int openpos;
    int state;
    int firstopen;
    int startpos;
} State;

typedef struct StartVector
{
    int data;
    struct StartVector *nextVector;
} StartVector;

typedef struct Start
{
    int count;
    struct StartVector *head;
    struct StartVector *current;
} Start;

void dynamicWork(StartVector*, char*);
void  sentWork(int,int,char*);

#endif