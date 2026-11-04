#include<stdio.h>
#include<stdlib.h>
#include"linkedList.h"

void* linkedList_guard;

typedef struct linkedList_node{
    void* value;
    struct linkedList_node* next;
}linkedList_node;

static linkedList_node* linkedList_node_new(linkedList_node* prev, void* v){
    linkedList_node* out = malloc(sizeof(linkedList_node));
    if(!out) { perror("malloc"); abort();}
    out->value = v;
    out->next = NULL;
    if(prev) prev->next = out;
    return out;
}

static void linkedList_init(linkedList* ll){
    linkedList_node* head = linkedList_node_new( NULL, linkedList_guard);
    ll->head = head;
    ll->length++;
}

linkedList* linkedList_new(void){
    static int llg;
    if (!linkedList_guard) linkedList_guard = &llg;
    linkedList* out = malloc(sizeof(linkedList));
    if(!out) { perror("malloc"); abort();}
    *out = (linkedList){};
    linkedList_init(out);
    return out;
}

static linkedList_node* linkedList_node_get(linkedList* ll, int num){
    linkedList_node* node = (linkedList_node*)ll->head;
    if(num >= ll->length || num < 0) {fprintf(stderr, "linked list index out of range.\n"); abort();}
    for(;num;num--) node = node->next;
    return node;
}
void* linkedList_get(linkedList* ll, int num){
    return linkedList_node_get(ll,num)->value;
}

void linkedList_add(linkedList* ll, void* v){
    linkedList_node_new( linkedList_node_get(ll, ll->length-1), v);
    ll->length++;
}

int linkedList_getElementNum(linkedList* ll){   return ll->length-1;}

linkedList* linkedList_copy(linkedList* ll){
    linkedList* out = linkedList_new();
    for(int i=1; i < ll->length; i++){
        linkedList_add(out, linkedList_get(ll, i));
    }
    return out;
}

static void linkedList_node_free(linkedList_node* lln){
    if(lln->next) linkedList_node_free(lln->next);
    free(lln);
}

void linkedList_free(linkedList* ll){
    linkedList_node_free(ll->head);      
    free(ll);
}
