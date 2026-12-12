#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

// Nome e versão do programa
//==========================
#define NOME_PROG "c-crono"
#define VER_PROG "1.0"

// Mapa dos dígitos de 0 a 9 (grade 3x5)
//=========================================
static const bool digitos[10][15] = {
    {1,1,1, 1,0,1, 1,0,1, 1,0,1, 1,1,1}, // 0
    {0,0,1, 0,0,1, 0,0,1, 0,0,1, 0,0,1}, // 1
    {1,1,1, 0,0,1, 1,1,1, 1,0,0, 1,1,1}, // 2
    {1,1,1, 0,0,1, 1,1,1, 0,0,1, 1,1,1}, // 3
    {1,0,1, 1,0,1, 1,1,1, 0,0,1, 0,0,1}, // 4
    {1,1,1, 1,0,0, 1,1,1, 0,0,1, 1,1,1}, // 5
    {1,1,1, 1,0,0, 1,1,1, 1,0,1, 1,1,1}, // 6
    {1,1,1, 0,0,1, 0,0,1, 0,0,1, 0,0,1}, // 7
    {1,1,1, 1,0,1, 1,1,1, 1,0,1, 1,1,1}, // 8
    {1,1,1, 1,0,1, 1,1,1, 0,0,1, 1,1,1}, // 9
};

// Cores disponíveis para o cronômetro
//====================================
static const int cores[] = {
    COLOR_GREEN, COLOR_CYAN, COLOR_YELLOW,
    COLOR_BLUE, COLOR_MAGENTA, COLOR_RED, COLOR_WHITE
};
static const int total_cores = (int)(sizeof(cores) / sizeof(cores[0]));

// Desenha um dígito grande na posição (lin, col)
//=============================================
static void desenhar_digito(int d, int lin, int col) {
    for (int i = 0; i < 15; i++) {
        int r = i / 3;
        int c = i % 3;
        int par = digitos[d][i] ? 1 : 0;

        wbkgdset(stdscr, COLOR_PAIR(par));
        mvwaddch(stdscr, lin + r * 2,     col + c * 2,     ' ');
        mvwaddch(stdscr, lin + r * 2,     col + c * 2 + 1, ' ');
        mvwaddch(stdscr, lin + r * 2 + 1, col + c * 2,     ' ');
        mvwaddch(stdscr, lin + r * 2 + 1, col + c * 2 + 1, ' ');
    }
}

// Desenha os dois pontos separadores entre blocos
//================================================
static void desenhar_pontos(int lin, int col) {
    wbkgdset(stdscr, COLOR_PAIR(1));
    mvwaddstr(stdscr, lin + 2, col, "  ");
    mvwaddstr(stdscr, lin + 6, col, "  ");
}

// Converte nome da cor para constante do ncurses
//==============================================
static int pegar_cor(const char *nome) {
    if (!nome) return COLOR_GREEN;
    if (strcmp(nome, "cyan") == 0)    return COLOR_CYAN;
    if (strcmp(nome, "yellow") == 0)  return COLOR_YELLOW;
    if (strcmp(nome, "blue") == 0)    return COLOR_BLUE;
    if (strcmp(nome, "magenta") == 0) return COLOR_MAGENTA;
    if (strcmp(nome, "red") == 0)     return COLOR_RED;
    if (strcmp(nome, "white") == 0)   return COLOR_WHITE;
    return COLOR_GREEN;
}

// Loop principal do cronômetro progressivo
//========================================
int main(int argc, char *argv[]) {
    if (argc > 1 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        printf("Uso: cronometro [cor]\n");
        printf("Cores: green, cyan, yellow, blue, magenta, red, white\n");
        printf("Teclas: [p] pausar/retomar | [r] zerar | [c] cor | [q] sair\n");
        return 0;
    }
    
    // Configurações iniciais e variáveis de controle
    //===============================================
    int cor = pegar_cor(argc > 1 ? argv[1] : NULL);
    int idx_cor = 0;
    bool pausado = false;
    bool rodando = true;
    long decorrido = 0;
    time_t ultimo = time(NULL);

    // Inicialização e configuração da interface ncurses
    //==================================================
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(0, -1, -1);
        init_pair(1, -1, cor);
    }
    
    // Cálculo do tempo decorrido
    //===========================
    while (rodando) {
        time_t agora = time(NULL);
        if (!pausado && agora > ultimo) {
            decorrido += (long)(agora - ultimo);
        }
        ultimo = agora;

        long total = decorrido;
        int h = (int)(total / 3600);
        int m = (int)((total % 3600) / 60);
        int s = (int)(total % 60);

        // Cálculo das dimensões e centralização do cronômetro
        //====================================================
        int alt, larg;
        getmaxyx(stdscr, alt, larg);

        int w_cron = 48;
        int h_cron = 10;
        int lin = (alt - h_cron) / 2;
        int col = (larg - w_cron) / 2;
        if (lin < 1) lin = 1;
        if (col < 1) col = 1;

        erase();

        wbkgdset(stdscr, COLOR_PAIR(0));
        mvprintw(1, 2, pausado ? "CRONOMETRO [PAUSADO]" : "CRONOMETRO [RODANDO]");

        desenhar_digito((h / 10) % 10, lin, col);
        desenhar_digito(h % 10,        lin, col + 7);
        desenhar_pontos(lin, col + 14);

        desenhar_digito(m / 10, lin, col + 17);
        desenhar_digito(m % 10, lin, col + 24);
        desenhar_pontos(lin, col + 31);

        desenhar_digito(s / 10, lin, col + 34);
        desenhar_digito(s % 10, lin, col + 41);

        wbkgdset(stdscr, COLOR_PAIR(0));
        mvprintw(alt - 1, 2, "%s v%s | [p] Pausar/retomar  [r] Zerar  [c] Cor  [q] Sair",
         NOME_PROG, VER_PROG);
        refresh();
        
        // Tratamento dos comandos do teclado
        //===================================
        int tecla = getch();
        if (tecla == 'q' || tecla == 'Q') {
            rodando = false;
        } else if (tecla == 'p' || tecla == 'P') {
            pausado = !pausado;
            ultimo = time(NULL);
        } else if (tecla == 'r' || tecla == 'R') {
            decorrido = 0;
            ultimo = time(NULL);
        } else if (tecla == 'c' || tecla == 'C') {
            idx_cor = (idx_cor + 1) % total_cores;
            cor = cores[idx_cor];
            if (has_colors()) {
                init_pair(1, -1, cor);
            }
        }

        struct timespec espera = {0, 100000000L}; // 100 ms
        nanosleep(&espera, NULL);
    }

    endwin();

    // Trata o encerramento do programa
    //==================================
    printf("Obrigado por usar %s v%s!\n", NOME_PROG, VER_PROG);

    // Encerra o programa sem erros
    //=============================
    return 0;
}
