#include<libxml/parser.h>
#include<libxml/tree.h>
#include<stdio.h>

static void xml_func(const char *, int, FILE *);
static int readPacket(char *, FILE *, int);


static int readPacket(char *mem, FILE *file, int size)
{
    int res = fread(mem,1,size,file);
    printf("Data:%s\n",mem);
    return res;
}


static void xml_func(const char *document, int length, FILE *file)
{
    xmlParserCtxtPtr ctx;
    char data[20];
    xmlDocPtr doc;
    int res;


    const char *filename = "test.xml";

    res = readPacket(data, file,18); 
    if(res <=0)
        fprintf(stderr,"Failed to parse @ First place\n");


    
    ctx = xmlCreatePushParserCtxt(NULL,NULL, data,res,filename);
    
    if(ctx == NULL)
    {
        fprintf(stderr,"Failed to parse\n");
        return ;
    }

    while ((res = readPacket(data,file,18)) > 0)
        xmlParseChunk(ctx,data,res,0);
 
    xmlParseChunk(ctx,data,res,1);

    doc = ctx->myDoc;
    res = ctx->wellFormed;
    
    
    return ;
}

int main()
{
    LIBXML_TEST_VERSION
    FILE *file;
    file = fopen("test.xml","r");
    fseek(file, 0, SEEK_END);
    long fsize = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *document  = malloc(fsize+1);

    xml_func(document,fsize,file);

    xmlCleanupParser();
    xmlMemoryDump();

    return 0;
}