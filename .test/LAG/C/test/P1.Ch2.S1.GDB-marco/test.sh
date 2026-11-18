#!/usr/bin/zsh

make

gdb -x ./gdb_showlist -x ./gdb_showlist_addition glist 
