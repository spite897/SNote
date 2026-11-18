/** \file

A program provide a simple linked list object, used for self study*/
#include<stdio.h>
#include<stdlib.h>
#include"linkedList.h"

/** \mainpage
This program was made for learning gtest from glib. It was reused for Doxygen
learning. I write this page to try out the Doxygen.

This program provide a simple linked list object, allowing to append elements,
read elements, copy linked list. 

In this Doc, linked list is simplified to <tt>LL</tt>.

For notes on compilation, see the \ref compilation page.
*/

/** \page compilation Compile the program

Save the following code to makefile.

\code
CFLAGS=-g -Wall -O3 `pkg-config --cflags glib-2.0`
LDLIBS=`pkg-config --libs glib-2.0`

ll_test: linkedList.o
\endcode

Having saved your makefile, use <tt>make</tt> to compile.

Make sure your OS having required packs installed.
*/

void* linkedList_guard; /**< The guard element, init when \ref linkedList_new was firstly called.*/

/** A build-in struct to provide LL node obj.
To read the value, use linkedList_get().
I once planned to make an iterate function. It's not done yet, so travesal is not 
supported.
*/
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

/** Create a new LL obj, with head element pointing to linkedList_guard.
If linkedList_guard haven't init, run this function will init it.

\return new LL obj.
*/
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
/** Return the value of the specific number from given LL.
Try reading a node out of index will lead to a err ( linked list index out of range. ).
Index counts from 1. Reading 0 index will get the guard element.

\param ll the LL to be read.
\param num the specific index to read.
\return value from LL. 
*/
void* linkedList_get(linkedList* ll, int num){
    return linkedList_node_get(ll,num)->value;
}

/** Append an element to given LL.

\param ll the LL to be appended.
\param v new element's value.
*/
void linkedList_add(linkedList* ll, void* v){
    linkedList_node_new( linkedList_node_get(ll, ll->length-1), v);
    ll->length++;
}

/** Get the element num of given LL.

\param ll the LL to be get num.
\return the element num.
*/
int linkedList_getElementNum(linkedList* ll){   return ll->length-1;}

/** Copy a LL obj from an existing LL obj.

\param ll the LL to be copied.
\return new LL obj, having copied data from arg.
*/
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

/** free the LL in the mem

\param ll the LL obj to free.
*/
void linkedList_free(linkedList* ll){
    linkedList_node_free(ll->head);      
    free(ll);
}
