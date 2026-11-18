/** \file
A program provide a simple linked list object, used for self study*/
extern void* linkedList_guard;

/** The LL obj.
Head was initially pointing to a node whose value pointing to linkedList_guard,so
as to the length is at least one even there haven't any LL element yet.To get 
number of elements, use linkedList_getElementNum().
*/
typedef struct linkedList{
    void* head;
    int length;
}linkedList;

linkedList* linkedList_new(void);
linkedList* linkedList_copy(linkedList* ll);
void* linkedList_get(linkedList* ll, int num);
void linkedList_free(linkedList* ll);
void linkedList_add(linkedList* ll, void* v);
int linkedList_getElementNum(linkedList* ll);
