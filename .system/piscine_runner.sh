#!/bin/bash
# Executor de testes comum para os exercicios adicionados (formato novo: colors.sh).
# Uso dentro de um tester.sh (executado a partir da pasta do exercicio):
#   source "../../../../../.system/piscine_runner.sh"
#   setup <nome> [main.c]     # compila referencia e aluno
#   t "arg1" "arg2" ...       # roda um teste com esses argumentos
#   finish                    # PASSED
# Em caso de falha escreve <raiz>/traceback (txt de falhas) e sai com 1.

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
EX_DIR="$(pwd)"
TRACE="$ROOT/traceback"
WORK="$(mktemp -d)"
TEST_N=0
RED=$'\e[31m'; GREEN=$'\e[32m'; BOLD=$'\e[1m'; RESET=$'\e[0m'

_cleanup() { rm -rf "$WORK"; }

_fail() {
	echo "${RED}${BOLD}FAIL${RESET}"
	{
		echo "================ FALHA: $NAME ================"
		echo "Data: $(date '+%d/%m/%Y %H:%M:%S')"
		echo
		printf '%s\n' "$@"
	} > "$TRACE"
	sed 's/^/  /' "$TRACE" | head -40
	_cleanup
	exit 1
}

setup() {
	NAME="$1"
	MAIN="$2"
	STU="$ROOT/rendu/$NAME/$NAME.c"
	[ -s "$STU" ] || _fail "Arquivo nao encontrado: rendu/$NAME/$NAME.c" \
		"Crie a pasta rendu/$NAME/ e coloque o seu $NAME.c dentro."
	local extra=()
	[ -n "$MAIN" ] && extra=("$EX_DIR/$MAIN")
	gcc -w -o "$WORK/ref" "$EX_DIR/$NAME.c" "${extra[@]}" -I"$EX_DIR" 2>/dev/null \
		|| _fail "Erro interno: a referencia de $NAME nao compilou."
	if ! gcc -Wall -Wextra -Werror -o "$WORK/stu" "$STU" "${extra[@]}" -I"$EX_DIR" 2> "$WORK/cc.log"; then
		_fail "ERRO DE COMPILACAO (gcc -Wall -Wextra -Werror):" "" "$(cat "$WORK/cc.log")"
	fi
}

_status_msg() {
	case "$1" in
		0) echo "" ;;
		124) echo "(TIMEOUT: seu programa demorou mais de 5s - loop infinito?)" ;;
		134) echo "(ABORT - double free / malloc corrompido?)" ;;
		136) echo "(FLOATING POINT EXCEPTION - divisao por zero?)" ;;
		138) echo "(BUS ERROR)" ;;
		139) echo "(SEGMENTATION FAULT)" ;;
		*) echo "" ;;
	esac
}

t() {
	TEST_N=$((TEST_N + 1))
	timeout 5 "$WORK/ref" "$@" > "$WORK/exp" 2>/dev/null
	( timeout 5 "$WORK/stu" "$@" > "$WORK/got" ) 2>/dev/null
	local st=$?
	local crash
	crash="$(_status_msg $st)"
	if [ -n "$crash" ] || ! cmp -s "$WORK/exp" "$WORK/got"; then
		local cmd="./$NAME"
		[ -n "$MAIN" ] && cmd="./$NAME (com o main de teste)"
		local a
		for a in "$@"; do cmd="$cmd $(printf '%q' "$a")"; done
		_fail "Teste #$TEST_N falhou." \
			"Comando: $cmd" \
			"$crash" \
			"--- Esperado (cat -e) ---" "$(cat -e "$WORK/exp")" \
			"--- Seu resultado (cat -e) ---" "$(cat -e "$WORK/got")" \
			"" \
			"Dica: '\$' marca o fim de cada linha (\\n)."
	fi
	printf "${GREEN}✔${RESET} "
}

finish() {
	echo
	echo "${GREEN}${BOLD}PASSED 🎉${RESET} ($TEST_N testes)"
	rm -f "$TRACE"
	_cleanup
	exit 0
}
