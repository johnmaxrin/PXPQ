#include"../autoregex/includes/regexapi.h"
#include<stdio.h>
#include<string.h>

int main(int c, char *argv[])
{
    char stringip[20];
    char pattern[10];

    strcpy(pattern,argv[1]);
    strcpy(stringip,argv[2]);

    int a = regexapi(pattern,stringip);
    printf("Res:%d\n",a);

    return 0;
}
