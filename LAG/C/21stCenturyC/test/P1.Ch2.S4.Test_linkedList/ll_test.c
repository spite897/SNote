#include<glib.h>
#include"linkedList.h"

typedef struct {
    linkedList* ll;
}llfixture;

void ll_setup(llfixture * lf, gconstpointer test_data){
    lf->ll = linkedList_new();
    linkedList_add( lf->ll, "var 1");
    linkedList_add( lf->ll, NULL );
}

void ll_teardown(llfixture * lf, gconstpointer test_data){
    linkedList_free( lf-> ll);
}

void testSup_check(linkedList* ll){
    char* got = linkedList_get(ll, 0);
    g_assert(got == linkedList_guard);
    got = linkedList_get(ll, 1);
    g_assert_cmpstr(got, ==, "var 1");
    got = linkedList_get(ll, 2);
    g_assert_cmpstr(got, ==, NULL);
}

void test_test(llfixture * lf, gconstpointer test_data){
    return;
}

void test_get(llfixture * lf, gconstpointer test_data){
    testSup_check(lf->ll);
}

void test_copy(llfixture * lf, gconstpointer test_data){
    linkedList* cp = linkedList_copy(lf->ll);
    testSup_check(cp);
    linkedList_free(cp);
}

void testSimp_index(){
    if (g_test_subprocess()){
        linkedList* ll = linkedList_new();
        linkedList_add(ll, "v1");
        linkedList_get(ll, 2);

        return;
        // 结束子程序
    }
    g_test_trap_subprocess(NULL, 0, 0);
    g_test_trap_assert_failed();
    g_test_trap_assert_stderr("linked list index out of range.\n");
}

int main(int argc, char** argv){
    g_test_init(&argc, &argv, NULL);
    g_test_add ("/set0/test glib", llfixture, NULL,
                    ll_setup,test_test,ll_teardown);
    g_test_add ("/set1/test ll_get", llfixture, NULL,
                    ll_setup,test_get,ll_teardown);
    g_test_add ("/set1/test ll_copy", llfixture, NULL,
                    ll_setup,test_copy,ll_teardown);
    g_test_add_func ("/set2/index err", testSimp_index);
    return g_test_run();
}
