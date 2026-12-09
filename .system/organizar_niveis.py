#!/usr/bin/env python3
"""Organiza os exercicios da Piscine por nivel de dificuldade.

Edite o dicionario EXAMES e rode:  python3 .system/organizar_niveis.py
Cada exercicio e copiado do "pool" (todas as versoes existentes) para
.subjects/PISCINE_PART/exam_XX/<nivel>/<nome>.

Escala usada (dificuldade crescente):
  D1  so imprimir algo fixo          only_a, hello, ft_putchar, aff_a ...
  D2  loop simples / ponteiros       ft_strlen, ft_swap, ft_strcpy, occ_a ...
  D3  percorrer string + logica      first_word, rot_13, ulstr, repeat_alpha ...
  D4  dois loops / conversoes        ft_atoi, inter, union, wdmatch, ft_putnbr ...
  D5  malloc                         ft_range, ft_strdup, ft_itoa ...
  D6  malloc + varias palavras       ft_split, rev_wstr, count_alpha ...
  D7  algoritmo                      flood_fill, str_maxlenoc ...
"""
import os
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PISC = os.path.join(ROOT, ".subjects", "PISCINE_PART")

EXAMES = {
    # EXAM WEEK 00 - 6 niveis (0-5)
    "exam_00": [
        ["only_a", "hello"],
        ["ft_countdown", "ft_print_numbers"],
        ["maff_alpha", "maff_revalpha"],
        ["ft_swap", "ft_strlen"],
        ["ft_strcmp", "ft_strrev"],
        ["ft_atoi"],
    ],
    # EXAM WEEK 01 - 8 niveis (0-7)
    "exam_01": [
        ["only_a", "only_z", "hello", "ft_putchar", "ft_star"],
        ["aff_a", "aff_z", "ft_countdown", "ft_print_numbers",
         "ft_print_alphabet", "ft_print_reverse_alphabet"],
        ["maff_alpha", "maff_revalpha", "aff_first_param", "aff_last_param",
         "ft_add", "ft_sub", "ft_mul", "ft_dec"],
        ["ft_swap", "ft_strlen", "ft_putstr", "ft_strcpy", "occ_a", "occ_z"],
        ["repeat_alpha", "ulstr", "search_and_replace"],
        ["first_word", "rev_print"],
        ["rot_13", "rotone"],
        ["last_word", "ft_strrev"],
    ],
    # EXAM WEEK 02 - 8 niveis (0-7)
    "exam_02": [
        ["ft_strlen", "ft_strcpy", "ft_putstr", "ft_swap"],
        ["first_word", "rev_print", "ulstr"],
        ["rot_13", "rotone", "search_and_replace"],
        ["repeat_alpha", "ft_strcmp", "ft_strrev", "alpha_mirror"],
        ["ft_putnbr", "rev_int_tab", "count_word", "last_word", "max"],
        ["ft_atoi", "ft_strdup", "inter", "is_power_of_2"],
        ["union", "wdmatch", "do_op", "print_bits"],
        ["reverse_bits", "swap_bits"],
    ],
    # EXAM FINAL - 15 niveis (0-14)
    "exam_03": [
        ["aff_a", "aff_z", "only_a", "only_z"],
        ["ft_print_numbers", "ft_countdown", "hello"],
        ["aff_first_param", "aff_last_param", "ft_strlen"],
        ["ft_strcpy", "ft_putstr", "ft_swap"],
        ["repeat_alpha", "first_word", "rev_print", "ulstr"],
        ["rot_13", "rotone", "search_and_replace", "fizzbuzz"],
        ["ft_strcmp", "ft_strrev", "alpha_mirror"],
        ["last_word", "ft_strdup", "ft_putnbr"],
        ["ft_atoi", "inter", "union", "wdmatch"],
        ["ft_range"],
        ["ft_itoa"],
        ["ft_split"],
        ["count_alpha", "rev_wstr"],
        ["flood_fill"],
        ["str_maxlenoc"],
    ],
}


def coletar_pool():
    """nome -> {exam: caminho} de todas as versoes existentes."""
    pool = {}
    for exam in sorted(os.listdir(PISC)):
        if not exam.startswith("exam_"):
            continue
        for lvl in os.listdir(os.path.join(PISC, exam)):
            ld = os.path.join(PISC, exam, lvl)
            for name in os.listdir(ld):
                pool.setdefault(name, {}).setdefault(exam, os.path.join(ld, name))
    return pool


def main():
    pool = coletar_pool()
    faltando = [n for ex in EXAMES.values() for lv in ex for n in lv if n not in pool]
    if faltando:
        sys.exit(f"Exercicios sem versao no pool: {faltando}")

    stage = os.path.join(PISC, ".novo")
    shutil.rmtree(stage, ignore_errors=True)
    for exam, niveis in EXAMES.items():
        for lvl, nomes in enumerate(niveis):
            for n in nomes:
                versoes = pool[n]
                # prefere a versao que ja estava neste exame
                src = versoes.get(exam) or next(iter(versoes.values()))
                shutil.copytree(src, os.path.join(stage, exam, str(lvl), n))
    for exam in EXAMES:
        shutil.rmtree(os.path.join(PISC, exam), ignore_errors=True)
        shutil.move(os.path.join(stage, exam), os.path.join(PISC, exam))
    shutil.rmtree(stage, ignore_errors=True)

    for exam, niveis in EXAMES.items():
        print(f"== {exam}")
        for lvl, nomes in enumerate(niveis):
            print(f"  {lvl:2}: {' '.join(nomes)}")


if __name__ == "__main__":
    main()
