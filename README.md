# crono-c

Cronômetro progressivo em C (`ncurses`) com dígitos grandes em blocos (`HH:MM:SS`) exibidos no terminal.

Funciona em Linux/Unix com GCC e `ncurses`.

## Instalação

Instale o `ncurses` e compile:

```bash
gcc crono_.c -o crono -lncurses

```

## Recursos

* Dígitos grandes em grade `3x5` com separadores visuais
* Ajuste automático da posição conforme o tamanho da janela
* Cor inicial por argumento e troca ao vivo
* Controles sem travar a contagem

## Uso

Rodar com cor padrão (`green`):

```bash
./crono

```

Escolher cor ou ver ajuda:

```bash
./crono cyan
./crono --help

```

### Opções e atalhos

* `cor` — Cor inicial: `green`, `cyan`, `yellow`, `blue`, `magenta`, `red`, `white`
* `-h, --help` — Exibe ajuda e sai
* `p` — Pausar / retomar
* `r` — Zerar
* `c` — Trocar cor
* `q` — Sair
