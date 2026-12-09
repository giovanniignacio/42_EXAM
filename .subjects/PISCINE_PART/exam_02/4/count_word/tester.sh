#!/bin/bash
# Tester gerado (formato novo: usa colors.sh do runner)
# colors.sh
source "../../../../../.system/piscine_runner.sh"
setup count_word
t 'hello world'
t '   '
t ''
t '	one	 two  three '
t 'a'
t '  lorem,ipsum  dolor	sit '
t
t 'a' 'b'
finish
