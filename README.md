# 42_EXAM v2 — versão em português
### Versão adaptada por [giovanniignacio](https://github.com/giovanniignacio)
### Projeto original: [mmheidat/42_EXAM](https://github.com/mmheidat/42_EXAM)

## Simulador dos exames da 42 com correção automática, para treinar.
## Piscine: Exam Week 00, 01, 02 e Exam Final

#### Aviso: este projeto não é feito pela 42 School. Os exercícios não são idênticos aos dos exames oficiais e não refletem a sua prova real na 42.

-----

### [INFO] Funciona em MAC e LINUX (o exame real é em Linux) e no Windows via WSL.

-----

## O que esta versão tem

- [x] Enunciados em **português** (`subject.pt.txt`) para todos os exercícios da Piscine
- [x] Novo **Exam Week 00**, com exercícios de nível inicial
- [x] Níveis reorganizados por ordem de dificuldade e novos exercícios (ft_putchar, ft_strlen, ft_swap, ft_add, occ_a...)
- [x] Verificação de **norminette** e de **funções proibidas** antes da correção
- [x] Mensagens de erro do `traceback` em português
- [x] Exam Final com 8 horas de prova (exames semanais com 4 horas)
- [x] Funciona **sem internet**: nenhuma telemetria ou dado é enviado
- [x] Correção de bugs do projeto original (ft_strdup, testers de ft_split e flood_fill)

E o que já existia no original:

- [x] Enunciado sorteado aleatoriamente
- [x] Tempo de espera crescente entre correções
- [x] Correção automática
- [x] Traceback com o resultado dos testes

## Como usar

Clone o repositório e rode `make`:

```bash
git clone https://github.com/giovanniignacio/42_EXAM.git
cd 42_EXAM
make
```

No menu, escolha a **Piscine Part** e o exame: Week 00, Week 01, Week 02 ou Final.

Durante a prova:

1. O enunciado sorteado aparece na pasta `subjects/`:
   - `subjects/subject.en.txt`: original em inglês
   - `subjects/subject.pt.txt`: versão em português
2. Crie a pasta do exercício dentro de `rendu/` e escreva sua solução nela (exemplo: `rendu/ft_strlen/ft_strlen.c`).
3. Quando terminar, digite `grademe` no simulador para corrigir.
4. Se errar, veja o motivo na pasta `traces/`.

📖 **Passo a passo completo: [GUIA.md](GUIA.md)**

## Opções

Defina estas variáveis de ambiente antes de rodar `make`:

| Variável | O que faz |
|---|---|
| `EXAM_TIME=<minutos>` | Muda a duração da prova (ex.: `EXAM_TIME=60 make`) |
| `EXAM_NO_NORM=1` | Não verifica a norminette |
| `EXAM_NO_FORBIDDEN=1` | Não verifica funções proibidas |

## Cheat codes
(Não funcionam no exame real da 42!) Ative antes com o comando `settings`, opção 2.

**remove_grade_time**: remove o tempo de espera entre as correções.
**force_success**: aprova o exercício atual automaticamente.
**new_ex**: sorteia outro exercício do mesmo nível.

## Privacidade

Nesta versão, todo envio de dados foi **desativado**: telemetria, relatório de erros, lista VIP, QR code e atualização automática (`git pull`). O simulador funciona totalmente offline.

## Aviso para a equipe da 42

Este projeto não é idêntico aos exames propostos e não reflete o exame oficial da 42. Ele existe apenas para ajudar os estudantes a treinar. A correção é feita comparando (DIFF) a saída da sua solução com a de uma solução de referência. O projeto é gratuito e open-source.

## Créditos

Todo o simulador foi criado por [mmheidat](https://github.com/mmheidat). Esta versão traduz os enunciados, reorganiza os exercícios e acrescenta as verificações descritas acima.

Se encontrar um problema em algum teste, abra uma *Issue* neste repositório.
