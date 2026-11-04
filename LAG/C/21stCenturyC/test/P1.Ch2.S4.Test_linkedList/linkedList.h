extern void* linkedList_guard;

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
