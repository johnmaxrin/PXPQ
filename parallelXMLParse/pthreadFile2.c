#include"pthreadFile2.h"


StartVector * sortList(StartVector * head)
{
    if(head ==NULL || head->nextVector == NULL)
        return head;
    
    StartVector *mid=head, *end=head, *temp=NULL, *l1,*l2;

    while(end != NULL && end->nextVector != NULL)
    {
        temp = mid;
        mid = mid->nextVector;
        end = (end->nextVector)->nextVector;
    }

    temp->nextVector = NULL;

    l1 = sortList(head);
    l2 = sortList(mid);

    return mergeSort(l1,l2);

}



StartVector * mergeSort(StartVector *l1, StartVector *l2)
{
    StartVector *ptr = (StartVector *)malloc(sizeof(StartVector));
    StartVector *curr = ptr;

    while(l1 != NULL && l2 != NULL)
    {
        if(l1->data <= l2->data)
        {
            curr->nextVector = l1;
            l1 = l1->nextVector;
        }
        else
        {
            curr->nextVector = l2;
            l2 = l2->nextVector;
        }

        curr = curr->nextVector;
    }

    if(l1 != NULL)
    {
        curr->nextVector = l1;
        l1 = l1->nextVector;
    }

    if(l2 != NULL)
    {
        curr->nextVector = l2;
        l2 = l2->nextVector;
    }

    return ptr->nextVector;
}



