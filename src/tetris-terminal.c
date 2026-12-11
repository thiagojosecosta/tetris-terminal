// BIBLIOTECAS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>
#include <string.h>

// VARIAVEIS

#define w 10
#define h 20

int board[h][w];
int shapes[7][4][2] = {
    {{-1, 0}, {0, 0}, {1, 0}, {2, 0}},
    {{0, 0}, {1, 0}, {0, 1}, {1, 1}},
    {{-1, 0}, {0, 0}, {1, 0}, {0, 1}},
    {{-1, 0}, {0, 0}, {1, 0}, {-1, 1}},
    {{-1, 0}, {0, 0}, {1, 0}, {1, 1}},
    {{0, 0}, {1, 0}, {-1, 1}, {0, 1}},
    {{-1, 0}, {0, 0}, {0, 1}, {1, 1}}};
int cur[4][2];
int kind;
int next_kind;
int show_help = 1;
int score = 0;
int lines = 0;
int best = 0;
int start_level = 0;
int level = 0;
int piece_points = 19;
int speed[10] = {50, 45, 40, 35, 30, 25, 20, 15, 10, 6};
int px = 4;
int py = 0;
int ox = 1;
int oy = 1;
int scr_cols = 80;
int scr_rows = 25;
int combo = 0;
int combo_timer = 0;

// TERMINAL

void prepare_terminal(void)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(console, &mode);
    SetConsoleMode(console, mode | 0X0004);
}

void goto_xy(int x, int y)
{
    printf("\x1b[%d;%dH", y, x);
}

void center_well(void)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

    scr_cols = info.srWindow.Right - info.srWindow.Left + 1;
    scr_rows = info.srWindow.Bottom - info.srWindow.Top + 1;

    ox = (scr_cols - 71) / 2 + 19;
    oy = (scr_rows - 24) / 2 + 1;

    if(ox < 19) ox = 19;
    if(oy < 1) oy = 1;

}

void print_center(int y, const char *text)
{
    int x = (scr_cols - (int)strlen(text)) / 2 + 1;
    if (x < 1) x = 1;
    goto_xy(x, y);
    printf("%s", text);
}

// PECAS E TABULEIRO

int is_piece(int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        if (px + cur[i][0] == x && py + cur[i][1] == y)
            return 1;
    }
    return 0;
}

int fits(int p[4][2], int x, int y)
{
    for (int i = 0; i < 4; i++)
    {
        int cx = x + p[i][0];
        int cy = y + p[i][1];

        if (cx < 0 || cx >= w)
            return 0;
        if (cy >= h)
            return 0;
        if (cy >= 0 && board[cy][cx])
            return 0;
    }
    return 1;
}

void rotate(void)
{
    if (kind == 1) return;

    int n[4][2];

    for (int i = 0; i < 4; i++)
    {
        n[i][0] = -cur[i][1];
        n[i][1] = cur[i][0];
    }

    if (fits(n, px, py))
    {
        for (int i = 0; i < 4; i++)
        {
            cur[i][0] = n[i][0];
            cur[i][1] = n[i][1];
        }
    }
}

void new_piece(void)
{
    kind = next_kind;
    next_kind = rand() % 7;

    for (int i = 0; i < 4; i++)
    {
        cur[i][0] = shapes[kind][i][0];
        cur[i][1] = shapes[kind][i][1];
    }

    px = w / 2 - 1;
    py = 0;
    piece_points = 19;
}

void lock_piece(void)
{
    for (int i = 0; i < 4; i++)
    {
        int y = py + cur[i][1];
        if (y >= 0)
            board[y][px + cur[i][0]] = 1;
    }
}

int find_full_lines(int rows[4])
{
    int n = 0;

    for (int y = 0; y < h; y++)
    {
        int full = 1;
        for (int x = 0; x < w; x++)
        {
            if (board[y][x] == 0)
            {
                full = 0;
                break;
            }
        }

        if (full && n < 4)
        {
            rows[n] = y;
            n++;
        }
    }

    return n;
}

int clear_lines(void)
{
    int cleared = 0;
    int y = h -1;

    while (y >= 0)
    {
        int full =1;
        for (int x = 0; x < w; x++)
        {
            if (board[y][x] == 0)
            {
                full = 0;
                break;
            }
        }

        if (full)
        {
            for (int yy = y; yy > 0; yy--)
                for (int x = 0; x < w; x++)
                    board[yy][x] = board[yy - 1][x];

            for (int x = 0; x < w; x++)
                board[0][x] = 0;

            cleared++;
        }
        else
        {
            y--;
        }
    }

    return cleared;

}

// DESENHO DO JOGO

void draw_wll(void)
{
    for (int y = 0; y < h; y++)
    {
        goto_xy(ox, oy + y);
        printf("<!");
        for (int x = 0; x < w; x++)
        {
            if (board[y][x] || is_piece(x, y))
                printf("[]");
            else
                printf(" .");
        }

        printf("!>");
    }

    goto_xy(ox, oy +h);
    printf("<!====================!>");
    goto_xy(ox + 2, oy + h +1);
    printf("\\/\\/\\/\\/\\/\\/\\/\\/\\/\\/");

    int lx = ox - 18;

    goto_xy(lx, oy); printf("LINHAS: %d", lines);
    goto_xy(lx, oy + 1); printf("NIVEL: %d", level);
    goto_xy(lx, oy + 2); printf("PONTOS: %d", score);
    goto_xy(lx, oy + 3); printf("RECORDE: %d", best);

    goto_xy(lx, oy + 5);
    if (combo_timer > 0 && combo == 2) printf("DUPLA!  ");
    else if (combo_timer > 0 && combo == 3) printf("TRIPLA! ");
    else if (combo_timer > 0 && combo == 4) printf("TETRIS! ");
    else printf("        ");

    goto_xy(lx, oy + 7); printf("PROXIMA:");
    goto_xy(lx, oy + 9); printf("        ");
    goto_xy(lx, oy + 10); printf("        ");

    if ( show_help)
    {
        for(int i = 0; i < 4; i++)
        {
            int bx = shapes[next_kind][i][0] + 1;
            int by = shapes[next_kind][i][1];
            goto_xy(lx + bx * 2, oy + 9 + by);
            printf("[]");
        }
    }

    int sx = ox + 28;

    goto_xy(sx, oy); printf("< >  MOVER               ");
    goto_xy(sx, oy + 1); printf("SETA CIMA GIRA           ");
    goto_xy(sx, oy + 2); printf("SETA BAIXO ACELERAR      ");
    goto_xy(sx, oy + 3); printf("ESPACO DERRUBAR          ");
    goto_xy(sx, oy + 4); printf("P PAUSAR                 ");
    goto_xy(sx, oy + 5); printf("Q SAIR                   ");
    goto_xy(sx, oy + 6);
    if (show_help) printf("H ESCONDER PROXIMA       ");
    else           printf("H MOSTRAR PROXIMA        ");

}

void flash_lines(int rows[4], int n)
{
    for (int k = 0; k < 6; k++)
    {
        for (int i = 0; i < n; i++)
        {
            goto_xy(ox + 2, oy + rows[i]);
            if (k % 2 == 0)
                printf("                    ");
            else
                printf("[][][][][][][][][][]");
        }
        Sleep(70);
    }
}

// PARTIDA

void reset_game(void)
{
    for(int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            board[y][x] = 0;

    score = 0;
    lines = 0;
    level = start_level;
    combo_timer = 0;
    printf("\x1b[2J");
    next_kind = rand() %7;
    new_piece();
}

int pause_game(void)
{
    goto_xy(ox + 5, oy + h + 2);
    printf("P - CONTINUAR");
    goto_xy(ox - 2, oy + h + 3);
    printf("M - MENU PRINCIPAL Q - SAIR");

    while (1)
    {
        int c = _getch();
        if (c == 0 || c == 224)
        {
            _getch();
            continue;
        }
        if (c == 'p' || c == 'P') break;
        if (c == 'm' || c == 'M') return 1;
        if (c == 'q' || c == 'Q') return 2;
    }

    goto_xy(ox + 5, oy + h + 2);
    printf("             ");
    goto_xy(ox - 2, oy + h + 3);
    printf("                           ");
    return 0;
}

int play(void)
{
    int tick = 0;
    int old_cols = scr_cols;
    int old_rows = scr_rows;

    while (1)
    {
        center_well();
        if (scr_cols != old_cols || scr_rows != old_rows)
        {
            old_cols = scr_cols;
            old_rows = scr_rows;
            printf("\x1b[2J");
        }

        draw_wll();
        Sleep(10);
        tick++;

        if (combo_timer > 0) combo_timer--;

        if (_kbhit())
        {
            int c = _getch();
            if (c == 0 || c == 224)
            {
                c = _getch();
                if (c == 75 && fits(cur, px - 1, py)) px--;
                if (c == 77 && fits(cur, px + 1, py)) px++;
                if (c == 72) rotate();
                if (c == 80) tick = speed[level];
            }
            else if (c == ' ')
            {
                while (fits(cur, px, py + 1)) py++;
                tick = speed[level];
            }
            else if (c == 'h' || c == 'H')
                show_help = !show_help;
            else if (c == 'p' || c == 'P')
            {
                int r = pause_game();
                if (r == 1) return 2;
                if (r == 2) return 1;
            }
            else if (c == 'q' || c == 'Q')
                return 1;
        }

        if(tick >= speed[level])
        {
            tick = 0;
            if(fits(cur, px, py + 1))
            {
                py++;
                if (piece_points > 0) piece_points--;
            }
            else
            {
                lock_piece();
                score += piece_points + 3 * level;
                if (!show_help) score += 5;
                int full[4];
                int nf = find_full_lines(full);
                if (nf > 0)
                {
                    draw_wll();
                    flash_lines(full, nf);
                }
                int n = clear_lines();
                lines += n;
                if (n >= 2)
                {
                    combo = n;
                    combo_timer = 200;
                }
                level = start_level + lines / 10;
                if (level > 9) level = 9;
                new_piece();
                if (!fits(cur, px, py))
                    return 0;

            }
        }
    }
}

int ask_restart(void)
{
    goto_xy(ox + 6, oy + h + 2);
    printf("FIM DE JOGO");
    goto_xy(ox - 2, oy + h + 3);
    printf("R - JOGAR DE NOVO Q - SAIR");

    while (1)
    {
        int c = _getch();
        if(c == 'r' || c == 'R') return 1;
        if(c == 'q' || c == 'Q') return 0;
    }
}

// TELA DE TITULO E MENU

void draw_menu(int sel)
{
    char bar[40];
    int top = (scr_rows - 12) / 2 + 1;
    if (top < 1) top = 1;

    printf("\x1b[2J");
    print_center(top,      "+---------------------+");
    print_center(top + 1,  "|    T E T R I S      |");
    print_center(top + 2,  "+---------------------+");
    print_center(top + 4,  "ESCOLHA O NIVEL");

    int x = (scr_cols - 30) / 2 + 1;
    if (x < 1) x = 1;
    goto_xy(x, top + 6);
    for (int i = 0; i < 10; i++)
    {
        if (i == sel)
            printf("\x1b[7m %d \x1b[27m", i);
        else
            printf(" %d ", i);
    }

    sprintf(bar, "VELOCIDADE [%.*s%.*s]", sel + 1, "##########", 9 - sel, "..........");
    print_center(top + 8, bar);

    print_center(top + 10, "< >  ESCOLHER      ENTER  JOGAR");
    print_center(top + 11, "0-9  ATALHO        Q  SAIR     ");

}

char *logo[9] = {
    "#########   #########   #########   ########    ###    ########",
    "#########   #########   #########   #########   ###   #########",
    "   ###      ###            ###      ###   ###   ###   ###      ",
    "   ###      ###            ###      ###   ###   ###   ###      ",
    "   ###      #######        ###      ########    ###   ######## ",
    "   ###      ###            ###      ######      ###         ###",
    "   ###      ###            ###      ###  ###    ###         ###",
    "   ###      #########      ###      ###   ###   ###   #########",
    "   ###      #########      ###      ###   ###   ###   ######## "};

void draw_title(void)
{
    int top = (scr_rows - 13) / 2 + 1;
    if (top < 1) top = 1;

    printf("\x1b[2J");
    print_center(scr_rows, "DESENVOLVIDO POR THIAGO COSTA");

    if (scr_cols < 65 || scr_rows < 14)
    {
        print_center(top + 4, "T E T R I S");
        return;
    }

    int x = (scr_cols - 63) / 2 + 1;
    for (int y = 0; y < 9; y++)
    {
        goto_xy(x, top + y);
        for (int i = 0; logo[y][i]; i++)
        {
            if (logo[y][i] == '#')
                putchar(y < 2 ? '!' : 'H');
            else
                putchar(' ');
        }
    }
}

void title_screen(void)
{
    char *msg   = "A P E R T E   E N T E R";
    char *blank = "                       ";
    int old_cols = 0;
    int old_rows = 0;
    int tick = 0;

    while (1)
    {
        if (_kbhit())
        {
            int c = _getch();
            if (c == 0 || c == 224) _getch();
            else if (c == '\r') return;
        }

        center_well();
        if (scr_cols != old_cols || scr_rows != old_rows)
        {
            old_cols = scr_cols;
            old_rows = scr_rows;
            draw_title();
            tick = 0;
        }

        int y = (scr_rows - 13) / 2 + 1 + 12;
        if (y < 13) y = 13;
        if (tick % 40 == 0) print_center(y, msg);
        if (tick % 40 == 25) print_center(y, blank);

        Sleep(20);
        tick++;
    }

}

int menu(void)
{
    int sel = start_level;
    int old_cols = 0;
    int old_rows = 0;
    int redraw = 1;

    while (1)
    {
        center_well();
        if (scr_cols != old_cols || scr_rows != old_rows)
        {
            old_cols = scr_cols;
            old_rows = scr_rows;
            redraw = 1;
        }

        if (redraw)
        {
            draw_menu(sel);
            redraw = 0;
        }

        if (!_kbhit())
        {
            Sleep(30);
            continue;
        }

        int c = _getch();
        if (c == 0 || c == 224)
        {
            c = _getch();
            if ((c == 75 || c == 80) && sel > 0) { sel--; redraw = 1; }
            if ((c == 77 || c == 72) && sel < 9) { sel++; redraw = 1; }
        }
        else if (c >= '0' && c <= '9')
        {
            sel = c - '0';
            redraw = 1;
        }
        else if (c == '\r' || c == ' ')
        {
            start_level = sel;
            return 1;
        }
        else if (c == 'q' || c == 'Q')
            return 0;
    }
}

// PROGRAMA PRINCIPAL

int main(void) {
    srand(time(NULL));
    prepare_terminal();
    printf("\x1b[?1049h");
    printf("\x1b[32m");
    printf("\x1b[?25l");
    center_well();
    title_screen();

    while (1)
    {
        if (!menu())
            break;
        reset_game();

        int result = play();

        if (score > best)
            best = score;

        if (result == 1)
            break;
        if (result == 2)
            continue;

        draw_wll();

        if(!ask_restart())
            break;
    }

    printf("\x1b[0m");
    printf("\x1b[2J\x1b[H");
    printf("\x1b[?25h");
    printf("\x1b[?1049l");
    return 0;
}
