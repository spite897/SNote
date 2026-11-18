#include<stdio.h>
#include<stdlib.h>

int main(){
    char *rep_str, *msg;
    int rep,i;

    printf("Hello, world.\n");

    rep_str = getenv("reps");
    rep     = rep_str ? atoi(rep_str) : 10;

    msg     = getenv("msg");
    if (!msg) msg = "Hello.";

    for (i=0; i< rep; i++)
        printf("%s\n",msg);

    return 0;
}
