#!/bin/bash
# Tester gerado (formato novo: usa colors.sh do runner)
# colors.sh
source "../../../../../.system/piscine_runner.sh"
setup str_maxlenoc
t 'ab' 'bac' 'abacabccabcb'
t 'bonjour' 'salut' 'bonjour' 'bonjour'
t 'xoxAoxo' 'xoxAox' 'oxAox' 'oxo' 'A' 'ooxAoxx' 'oxooxo' 'Axo'
t 'bosdsdfnjodur' 'atehhellosd' 'afkuonjosurafg' 'headfgllosf' 'fghellosag' 'afdfbosnjourafg'
t
t 'unico'
t 'abcdef' 'xxcdexx' 'cde'
t 'aaa' 'bbb'
finish
