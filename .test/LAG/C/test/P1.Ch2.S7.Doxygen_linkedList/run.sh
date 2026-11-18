#!/usr/bin/zsh

rm tmp
make 2> tmp

more tmp

./ll_test
