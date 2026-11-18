cat > makefile << '---'
CFLAGS=-g -Wall -O0 `pkg-config --cflags glib-2.0` -fprofile-arcs -ftest-coverage
LDLIBS=`pkg-config --libs glib-2.0`

dict_test: dict.o keyval.o
---

make

./dict_test
for i in *gcda; do gcov $i; done;
grep -C3 '#####' *.c.gcov
# -C3 : 列出上下三行
