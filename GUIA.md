# Guia de uso do 42_EXAM

Passo a passo para treinar os exames da Piscine com este simulador.

---

## 1. Instalação

Você precisa de `git`, `make`, `gcc` (ou `cc`) e, de preferência, da `norminette`.

```bash
git clone https://github.com/giovanniignacio/42_EXAM.git
cd 42_EXAM
make
```

Na primeira vez o simulador é compilado, o que leva alguns segundos. Das próximas vezes basta entrar na pasta e rodar `make`.

> Se a `norminette` não estiver instalada, essa verificação é pulada automaticamente.

---

## 2. Use dois terminais

O simulador precisa ficar aberto durante a prova inteira. Trabalhe assim:

| Terminal 1 | Terminal 2 (ou VS Code) |
|---|---|
| Simulador rodando (`make`) | Onde você lê o enunciado e escreve o código |

---

## 3. Escolhendo o exame

No menu inicial:

| Opção | O que é |
|---|---|
| `1` | **Piscine Part**: os exames da Piscine |
| `2` | Student Part: Exam Ranks (sem exercícios nesta versão) |
| `3` | Settings: configurações (veja a seção 7) |

Depois de entrar na Piscine Part:

| Opção | Exame | Níveis | Tempo |
|---|---|---|---|
| `1` | Exam Week 00 | 6 | 4h |
| `2` | Exam Week 01 | 8 | 4h |
| `3` | Exam Week 02 | 8 | 4h |
| `4` | Exam Final | 15 | 8h |
| `0` | Voltar | | |

Confirme com `y` e aperte Enter para começar. O relógio começa a correr nesse momento.

---

## 4. Durante a prova

### Lendo o enunciado

O exercício sorteado aparece na pasta `subjects/`:

```
subjects/subject.en.txt   ← original em inglês (igual ao exame real)
subjects/subject.pt.txt   ← versão em português
```

Leia com atenção estas linhas do enunciado:

- **Assignment name**: o nome do exercício
- **Expected files**: o nome exato do arquivo que você deve entregar
- **Allowed functions**: as únicas funções que você pode usar

### Escrevendo a solução

Crie uma pasta com o **nome do exercício** dentro de `rendu/` e coloque seu arquivo nela:

```
42_EXAM/
└── rendu/
    └── ft_strlen/
        └── ft_strlen.c
```

```bash
mkdir -p rendu/ft_strlen
code rendu/ft_strlen/ft_strlen.c     # ou vim, nano...
```

> Se o enunciado pede uma **função**, entregue só a função, sem `main`. Se pede um **programa**, entregue o arquivo com `main`.

### Corrigindo

Quando terminar, digite no simulador:

```
grademe
```

O simulador vai:

1. Verificar se o arquivo existe com o nome certo
2. Rodar a **norminette**
3. Procurar **funções proibidas**
4. Compilar e comparar a saída do seu código com a de uma solução de referência

Se tudo passar, você sobe de nível e recebe um novo exercício.

---

## 5. Quando você erra

Aparece `>>>>>>>>>> FAILURE <<<<<<<<<<` e o motivo é salvo em:

```
traces/<nivel>-<tentativa>_<exercicio>.trace
```

Exemplo: `traces/2-1_ft_strlen.trace`. O arquivo mostra o teste que falhou, a saída do seu código e a saída esperada. Também mostra se o erro foi de norminette ou de função proibida.

Depois de um erro:

- O exercício **muda** (um novo é sorteado no mesmo nível).
- Há um **tempo de espera** antes do próximo `grademe`, e ele cresce a cada erro, como no exame real.

---

## 6. Comandos do simulador

| Comando | O que faz |
|---|---|
| `grademe` | Corrige o exercício atual |
| `status` | Mostra nível, exercício atual e tempo restante |
| `help` | Lista os comandos |
| `settings` | Abre as configurações |
| `finish` / `exit` / `quit` | Encerra a prova (pede confirmação com `yes`; o progresso é perdido) |

### Cheat codes

Eles vêm **desativados**. Para usar, digite `settings` e ative a opção `2. Enable cheat commands`.

| Comando | O que faz |
|---|---|
| `new_ex` | Sorteia outro exercício do mesmo nível |
| `force_success` | Aprova o exercício atual |
| `remove_grade_time` | Remove o tempo de espera entre correções |

> Se você usar algum cheat, o simulador avisa no final quantos usou.

---

## 7. Configurações (`settings`)

| Opção | O que faz |
|---|---|
| `1. Enable exercises you already passed` | Permite sortear de novo exercícios que você já acertou |
| `2. Enable cheat commands` | Libera os cheat codes |

---

## 8. Opções na linha de comando

| Comando | O que faz |
|---|---|
| `EXAM_TIME=60 make` | Prova com 60 minutos (use qualquer número) |
| `EXAM_NO_NORM=1 make` | Não verifica a norminette |
| `EXAM_NO_FORBIDDEN=1 make` | Não verifica funções proibidas |

Dá para combinar: `EXAM_TIME=30 EXAM_NO_NORM=1 make`.

---

## 9. Fechou sem querer?

Se você fechar o terminal no meio da prova, rode `make` de novo. O simulador pergunta:

- `1`: **continuar** a prova de onde parou (o tempo continuou correndo)
- `2`: **apagar** a prova e começar outra

---

## 10. Pastas importantes

| Pasta | Conteúdo |
|---|---|
| `rendu/` | Onde **você** escreve as soluções |
| `subjects/` | Enunciado do exercício atual (EN e PT) |
| `traces/` | Relatórios de cada erro |
| `success/` | Cópia das soluções que você acertou (bom para revisar depois) |

Nenhuma delas vai para o git. Elas ficam só na sua máquina.

---

## 11. Problemas comuns

**"Arquivo não encontrado"**
A pasta ou o arquivo está com nome errado. Confira o *Expected files* do enunciado; maiúsculas e minúsculas fazem diferença.

**Reprovou na norminette mas o código funciona**
Corrija a norma: é um bom treino. Se preferir desligar essa verificação, use `EXAM_NO_NORM=1 make`.

**Quero a verificação da norminette**
Instale com `python3 -m pip install norminette`. Sem ela, o simulador simplesmente pula essa etapa.

**Erro de compilação no `make`**
Rode `make re` para recompilar o simulador do zero.

---

Bons estudos e boa prova! 🚀
