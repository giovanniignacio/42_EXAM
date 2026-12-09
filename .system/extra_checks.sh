#!/bin/bash
# Verificacoes extras antes do tester: norminette + funcoes proibidas.
# Uso: bash .system/extra_checks.sh <pasta_do_exercicio> <nome_do_exercicio>
# Retorna 0 se tudo OK; senao escreve o motivo em ./traceback e retorna 1.
# Desativar: EXAM_NO_NORM=1 (pula norminette) / EXAM_NO_FORBIDDEN=1 (pula funcoes).

EX_DIR="$1"
EX_NAME="$2"
SUBJECT="$EX_DIR/attachment/subject.en.txt"
[ -f "$SUBJECT" ] || SUBJECT="$EX_DIR/sub.txt"
RENDU="rendu/$EX_NAME"
TRACE="traceback"
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

RED=$'\e[31m'; GREEN=$'\e[32m'; RESET=$'\e[0m'
fail=0

# Arquivos esperados (linha "Expected files")
expected=$(grep -m1 -i "^Expected files" "$SUBJECT" 2>/dev/null | cut -d: -f2- | tr ',' ' ')
files=()
set -f
for f in $expected; do
	set +f
	# aceita nomes fixos e padroes como *.c / *.h
	for g in "$RENDU"/$f; do
		[ -f "$g" ] && files+=("$g")
	done
	set -f
done
set +f
# Sem arquivos encontrados: deixa o tester original reportar o erro
[ ${#files[@]} -eq 0 ] && exit 0

: > "$TMP/report"

# ---------------------------------------------------------------- norminette
if [ -z "$EXAM_NO_NORM" ] && command -v norminette >/dev/null 2>&1; then
	norminette "${files[@]}" > "$TMP/norm" 2>&1
	# No exame nao ha cabecalho 42: ignora INVALID_HEADER
	grep -v "INVALID_HEADER" "$TMP/norm" > "$TMP/norm2"
	if grep -qE "^Error:" "$TMP/norm2"; then
		fail=1
		echo "${RED}✗ Norminette: KO${RESET}"
		{
			echo "=== NORMINETTE: KO ==="
			grep -E "^Error:" "$TMP/norm2"
			echo
		} >> "$TMP/report"
	else
		echo "${GREEN}✔ Norminette: OK${RESET}"
	fi
fi

# ------------------------------------------------------- funcoes proibidas
if [ -z "$EXAM_NO_FORBIDDEN" ]; then
	allowed_line=$(grep -m1 -i "^Allowed functions" "$SUBJECT" 2>/dev/null | cut -d: -f2-)
	allowed=$(echo "$allowed_line" | tr ',' ' ' | tr -s ' ' '\n' | grep -viE '^(none|-|)$')
	# O gcc troca printf por puts/putchar quando pode
	echo "$allowed" | grep -qx printf && allowed="$allowed"$'\n'"puts"$'\n'"putchar"
	# Simbolos que o compilador insere sozinho
	allowed="$allowed"$'\n'"__stack_chk_fail"$'\n'"_GLOBAL_OFFSET_TABLE_"$'\n'"__gmon_start__"

	used=""
	for f in "${files[@]}"; do
		obj="$TMP/$(basename "$f").o"
		if gcc -O0 -fno-builtin -c "$f" -I"$EX_DIR" -I"$RENDU" -o "$obj" 2>/dev/null; then
			used="$used"$'\n'"$(nm -u "$obj" | awk '{print $NF}')"
		fi
	done
	# Simbolos definidos nos proprios arquivos do aluno nao contam
	defined=$(for o in "$TMP"/*.o; do [ -f "$o" ] && nm --defined-only "$o" | awk '{print $NF}'; done)

	forbidden=$(echo "$used" | sed '/^$/d' | sort -u | while read -r sym; do
		echo "$allowed" | grep -qx "$sym" && continue
		echo "$defined" | grep -qx "$sym" && continue
		echo "$sym"
	done)

	if [ -n "$forbidden" ]; then
		fail=1
		echo "${RED}✗ Funcoes proibidas: $(echo $forbidden)${RESET}"
		{
			echo "=== FUNCOES PROIBIDAS ==="
			echo "Permitidas pelo subject:${allowed_line:- (nenhuma)}"
			echo "Usadas no seu codigo e nao permitidas:"
			echo "$forbidden" | sed 's/^/  - /'
			echo
		} >> "$TMP/report"
	else
		echo "${GREEN}✔ Funcoes permitidas: OK${RESET}"
	fi
fi

if [ $fail -ne 0 ]; then
	cp "$TMP/report" "$TRACE"
	exit 1
fi
exit 0
