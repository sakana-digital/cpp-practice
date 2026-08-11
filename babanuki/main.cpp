/* ジジ抜き・ババ抜き */

#include <stdio.h>
#include <time.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#include <conio.h>

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13

/* 色のエスケープシーケンス */
#define COLOR_RESET "\x1b[0m"
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_BLUE "\x1b[34m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN "\x1b[36m"
#define COLOR_WHITE "\x1b[37m"
#define COLOR_BRIGHT_RED "\x1b[91m"
#define COLOR_BRIGHT_GREEN "\x1b[92m"
#define COLOR_BRIGHT_YELLOW "\x1b[93m"
#define COLOR_BRIGHT_CYAN "\x1b[96m"
#define COLOR_BRIGHT_MAGENTA "\x1b[45m"

/* グローバル変数・定数 */
int gamemode;

/* 開始時のメニュー */
int menu()
{
    int selected = 0;
    int key;

    system("cls");
    printf(COLOR_BRIGHT_CYAN "~~（お手製）　ババ抜き・ジジ抜き　ゲームへようこそ ~~\n\n" COLOR_RESET);
    Sleep(500);
    printf(COLOR_YELLOW "どちらを遊ぶか選択してください！\n\n" COLOR_RESET);
    Sleep(500);
    printf(COLOR_BRIGHT_GREEN ">> ババ抜き\n" COLOR_RESET);
    printf("   ジジ抜き\n");
    printf(COLOR_CYAN "\n矢印キー: 選択\nEnter: 決定\n" COLOR_RESET);

    while (1) {
        key = _getch();

        if (key == 0x00 || key == 0xE0) {
            key = _getch();

            if (key == KEY_UP) {
                selected = 0;

                system("cls");

                printf(COLOR_BRIGHT_CYAN "~~（お手製）　ババ抜き・ジジ抜き　ゲームへようこそ ~~\n\n" COLOR_RESET);
                printf(COLOR_YELLOW "どちらを遊ぶか選択してください！\n\n" COLOR_RESET);
                printf(COLOR_BRIGHT_GREEN ">> ババ抜き\n" COLOR_RESET);
                printf("   ジジ抜き\n");
                printf(COLOR_CYAN "\n矢印キー: 選択\nEnter: 決定\n" COLOR_RESET);

            } else if (key == KEY_DOWN) {
                selected = 1;

                system("cls");

                printf(COLOR_BRIGHT_CYAN "~~（お手製）　ババ抜き・ジジ抜き　ゲームへようこそ ~~\n\n" COLOR_RESET);
                printf(COLOR_YELLOW "どちらを遊ぶか選択してください！\n\n" COLOR_RESET);
                printf("   ババ抜き\n");
                printf(COLOR_BRIGHT_GREEN ">> ジジ抜き\n" COLOR_RESET);
                printf(COLOR_CYAN "\n矢印キー: 選択\nEnter: 決定\n" COLOR_RESET);

            }
        } else if (key == KEY_ENTER) {
            gamemode = selected;

            break;
        }
    }

    return gamemode;
}

/* 文字に色をつけるための部分 */
int escape_sequence()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) {
        return 1;
    }

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) {
        return 1;
    }

    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(hOut, dwMode)) {
        return 1;
    }

    return 0;
}

/* ゲーム本体 */
int main()
{
    escape_sequence();
    menu();

    int i, j, k;
    int cards[13][4], joker = 0;
    int player_count, cpu_count;
    int removed_card = -1, removed_suit = -1;

    system("cls");

    srand((unsigned)time(NULL));

    /* カードを配る */
    int tmp = 0;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < 4; j++) {
            if (tmp < 26) {
                cards[i][j] = 1;
            } else {
                cards[i][j] = 2;
            }

            tmp++;
        }
    }

    for (i = 51; i > 0; i--) {
        int r = rand() % (i + 1);

        int i1 = i / 4;
        int j1 = i % 4;

        int i2 = r / 4;
        int j2 = r % 4;

        int tmp1 = cards[i1][j1];
        cards[i1][j1] = cards[i2][j2];
        cards[i2][j2] = tmp1;
    }

    if (gamemode == 0) {
        printf(COLOR_BRIGHT_YELLOW "ババ抜きを開始します！\n\n" COLOR_RESET);

        joker = rand() % 2 + 1;

        Sleep(1000);

        if (joker == 1) {
            printf(COLOR_BRIGHT_RED "あなたにジョーカーが配られました！\n\n" COLOR_RESET);
        } else {
            printf(COLOR_YELLOW "CPUにジョーカーが配られたようです...\n\n" COLOR_RESET);
        }

        Sleep(500);

        printf(COLOR_CYAN "Enterキーを押して続ける..." COLOR_RESET);
        while (_getch() != KEY_ENTER);

    } else {
        printf(COLOR_BRIGHT_YELLOW "ジジ抜きを開始します！\n\n" COLOR_RESET);

        removed_card = rand() % 13;
        removed_suit = rand() % 4;
        cards[removed_card][removed_suit] = 0;

        printf(COLOR_MAGENTA "ジジが決まりました...\n" COLOR_RESET);
        Sleep(1000);
    }

    /* 配ったカードのペア消し */
    printf("\n\n最初の手札からペアを消します...");

    for (i = 0; i < 13; i++) {
        int player_pair = 0, cpu_pair = 0;

        /* 自分 */
        for (j = 0; j < 4; j++) {
            if (cards[i][j] == 1) player_pair++;
        }

        if (player_pair >= 2) {
            int removed = 0;

            for (j = 0; j < 4; j++) {
                if (cards[i][j] == 1 && removed < 2) {
                    cards[i][j] = 0;

                    removed++;
                }
            }
        }

        /* CPU */
        for (j = 0; j < 4; j++) {
            if (cards[i][j] == 2) cpu_pair++;
        }

        if (cpu_pair >= 2) {
            int removed = 0;

            for (j = 0; j < 4; j++) {
                if (cards[i][j] == 2 && removed < 2) {
                    cards[i][j] = 0;

                    removed++;
                }
            }
        }
    }

    Sleep(2000);

    /* 本番 */
    int turn = 1;

    while (1) {
        /* ターンのカウント */
        player_count = 0;
        cpu_count = 0;
        for (i = 0; i < 13; i++) {
            for (j = 0; j < 4; j++) {
                if (cards[i][j] == 1) player_count++;
                if (cards[i][j] == 2) cpu_count++;
            }
        }

        if (gamemode == 0 && joker == 1) player_count++;
        if (gamemode == 0 && joker == 2) cpu_count++;

        /* 勝敗 */
        if (player_count == 0 && joker != 1) {
            system("cls");
            printf(COLOR_BRIGHT_YELLOW "========================================\n" COLOR_RESET);
            printf(COLOR_BRIGHT_GREEN "   あなたの勝ちです！\n" COLOR_RESET);
            printf(COLOR_BRIGHT_YELLOW "========================================\n" COLOR_RESET);

            if (gamemode == 1) {
                printf(COLOR_MAGENTA "\n除外されていたカードは...\n" COLOR_RESET);
                char* suit;
                char* color;
                if (removed_suit == 0) {
                    suit = "スペード"; color = COLOR_BLUE;
                } else if (removed_suit == 1) {
                    suit = "ハート"; color = COLOR_RED;
                } else if (removed_suit == 2) {
                    suit = "ダイヤ"; color = COLOR_YELLOW;
                } else { 
                    suit = "クラブ"; color = COLOR_GREEN;
                }

                if (removed_card == 0) {
                    printf("%s%s の A でした！%s\n", color, suit, COLOR_RESET);
                } else if (removed_card < 10) {
                    printf("%s%s の %d でした！%s\n", color, suit, removed_card + 1, COLOR_RESET);
                } else if (removed_card == 10) {
                    printf("%s%s の J(ジャック) でした！%s\n", color, suit, COLOR_RESET);
                } else if (removed_card == 11) {
                    printf("%s%s の Q(クイーン) でした！%s\n", color, suit, COLOR_RESET);
                } else if (removed_card == 12) {
                    printf("%s%s の K(キング) でした！%s\n", color, suit, COLOR_RESET);
                }
            }

            break;
        }
        if (cpu_count == 0 && joker != 2) {
            system("cls");
            printf(COLOR_BRIGHT_YELLOW "========================================\n" COLOR_RESET);
            printf(COLOR_BRIGHT_RED "   CPUの勝ちです...\n" COLOR_RESET);
            printf(COLOR_BRIGHT_YELLOW "========================================\n" COLOR_RESET);

            /* ジジを表示 */
            if (gamemode == 1) {
                printf(COLOR_MAGENTA "\n除外されていたカードは...\n" COLOR_RESET);
                char* suit;
                char* color;
                if (removed_suit == 0) { suit = "スペード"; color = COLOR_BLUE; }
                else if (removed_suit == 1) { suit = "ハート"; color = COLOR_RED; }
                else if (removed_suit == 2) { suit = "ダイヤ"; color = COLOR_YELLOW; }
                else { suit = "クラブ"; color = COLOR_GREEN; }

                if (removed_card == 0) printf("%s%s の A でした！%s\n", color, suit, COLOR_RESET);
                else if (removed_card < 10) printf("%s%s の %d でした！%s\n", color, suit, removed_card + 1, COLOR_RESET);
                else if (removed_card == 10) printf("%s%s の J(ジャック) でした！%s\n", color, suit, COLOR_RESET);
                else if (removed_card == 11) printf("%s%s の Q(クイーン) でした！%s\n", color, suit, COLOR_RESET);
                else if (removed_card == 12) printf("%s%s の K(キング) でした！%s\n", color, suit, COLOR_RESET);
            }

            break;
        }

        /* プレイ画面 */
        system("cls");
        printf(COLOR_CYAN "========================================\n" COLOR_RESET);
        printf(COLOR_YELLOW "  あなたの手札: " COLOR_BRIGHT_GREEN "%d枚" COLOR_YELLOW "  |  CPUの手札: " COLOR_BRIGHT_RED "%d枚\n" COLOR_RESET, player_count, cpu_count);
        printf(COLOR_CYAN "========================================\n\n" COLOR_RESET);

        /* 自分 */
        printf(COLOR_BRIGHT_CYAN "【あなたの手札】\n" COLOR_RESET);
        for (i = 0; i < 13; i++) {
            for (j = 0; j < 4; j++) {
                if (cards[i][j] == 1) {
                    char* suit;
                    char* color;
                    if (j == 0) { suit = "スペード"; color = COLOR_BLUE; }
                    else if (j == 1) { suit = "ハート"; color = COLOR_RED; }
                    else if (j == 2) { suit = "ダイヤ"; color = COLOR_YELLOW; }
                    else { suit = "クラブ"; color = COLOR_GREEN; }

                    if (i == 0) printf("%s%s-A(1)%s  ", color, suit, COLOR_RESET);
                    else if (i < 10) printf("%s%s-%d%s  ", color, suit, i + 1, COLOR_RESET);
                    else if (i == 10) printf("%s%s-J(ジャック)%s  ", color, suit, COLOR_RESET);
                    else if (i == 11) printf("%s%s-Q(クイーン)%s  ", color, suit, COLOR_RESET);
                    else if (i == 12) printf("%s%s-K(キング)%s  ", color, suit, COLOR_RESET);
                }
            }
        }

        if (gamemode == 0 && joker == 1) {
            printf(COLOR_BRIGHT_MAGENTA "Joker" COLOR_RESET);
        }

        printf("\n\n");

        /* カード選択 */
        if (turn == 1) {
            printf(COLOR_BRIGHT_GREEN "--- あなたのターン ---\n" COLOR_RESET);
            printf(COLOR_YELLOW "CPUの手札からカードを1枚引きます...\n\n" COLOR_RESET);
            int choice;
            printf(COLOR_CYAN "1から%dまでの数字を入力してカードを選んでください: " COLOR_RESET, cpu_count);
            scanf("%d", &choice);

            while (choice < 1 || choice > cpu_count) {
                printf(COLOR_RED "無効な入力です。1から%dまでの数字を入力してください: " COLOR_RESET, cpu_count);
                scanf("%d", &choice);
            }
            int drawn = 0;
            int target = choice - 1;

            /* ジョーカー */
            if (gamemode == 0 && joker == 2 && target == cpu_count - 1) {
                printf(COLOR_BRIGHT_RED "\n\nジョーカーを引きました！\n\n" COLOR_RESET);
                joker = 1;
                drawn = 1;
            }

            /* 普通の */
            if (!drawn && cpu_count > 0) {
                int count = 0;
                for (i = 0; i < 13 && !drawn; i++) {
                    for (j = 0; j < 4 && !drawn; j++) {
                        if (cards[i][j] == 2) {
                            if (count == target) {
                                cards[i][j] = 1;

                                char* suit;
                                char* color;
                                if (j == 0) { suit = "スペード"; color = COLOR_BLUE; }
                                else if (j == 1) { suit = "ハート"; color = COLOR_RED; }
                                else if (j == 2) { suit = "ダイヤ"; color = COLOR_YELLOW; }
                                else { suit = "クラブ"; color = COLOR_GREEN; }

                                printf("\n\n");
                                if (i == 0) printf("%s%s の A を引きました！%s\n", color, suit, COLOR_RESET);
                                else if (i < 10) printf("%s%s の %d を引きました！%s\n", color, suit, i + 1, COLOR_RESET);
                                else if (i == 10) printf("%s%s の J(ジャック) を引きました！%s\n", color, suit, COLOR_RESET);
                                else if (i == 11) printf("%s%s の Q(クイーン) を引きました！%s\n", color, suit, COLOR_RESET);
                                else if (i == 12) printf("%s%s の K(キング) を引きました！%s\n", color, suit, COLOR_RESET);

                                /* ペアチェック */
                                int pair_count = 0;
                                for (k = 0; k < 4; k++) {
                                    if (cards[i][k] == 1) pair_count++;
                                }

                                if (pair_count >= 2) {
                                    printf(COLOR_BRIGHT_YELLOW "ペアができました！捨てます。\n\n" COLOR_RESET);
                                    int removed = 0;
                                    for (k = 0; k < 4; k++) {
                                        if (cards[i][k] == 1 && removed < 2) {
                                            cards[i][k] = 0;
                                            removed++;
                                        }
                                    }
                                    Sleep(1500);
                                } else {
                                    printf("\n");
                                    printf(COLOR_CYAN "Enterキーを押して続ける..." COLOR_RESET);
                                    while (_getch() != KEY_ENTER);
                                }

                                drawn = 1;
                            }
                            count++;
                        }
                    }
                }
            }

            turn = 2;

        } else {
            /* CPUターン */
            printf(COLOR_BRIGHT_RED "--- CPUのターン ---\n" COLOR_RESET);
            printf(COLOR_YELLOW "CPUがあなたの手札からカードを引きます...\n\n" COLOR_RESET);
            printf(COLOR_CYAN "Enterキーを押して続ける..." COLOR_RESET);
            while (_getch() != KEY_ENTER);

            /* プレイヤーの手札からランダムに1枚引く */
            int drawn = 0;

            /* まずジョーカーチェック */
            if (gamemode == 0 && joker == 1 && player_count > 0 && rand() % (player_count) == 0) {
                printf(COLOR_BRIGHT_YELLOW "\n\nCPUがジョーカーを引きました！\n\n" COLOR_RESET);
                joker = 2;
                drawn = 1;
            }

            /* 通常カードを引く */
            if (!drawn && player_count > 0) {
                int target = rand() % player_count;
                int count = 0;
                for (i = 0; i < 13 && !drawn; i++) {
                    for (j = 0; j < 4 && !drawn; j++) {
                        if (cards[i][j] == 1) {
                            if (count == target) {
                                cards[i][j] = 2;

                                printf(COLOR_YELLOW "\n\nCPUがカードを引きました。\n" COLOR_RESET);

                                /* ペアチェック */
                                int pair_count = 0;
                                for (k = 0; k < 4; k++) {
                                    if (cards[i][k] == 2) pair_count++;
                                }

                                if (pair_count >= 2) {
                                    printf(COLOR_BRIGHT_YELLOW "CPUがペアを捨てました。\n\n" COLOR_RESET);
                                    int removed = 0;
                                    for (k = 0; k < 4; k++) {
                                        if (cards[i][k] == 2 && removed < 2) {
                                            cards[i][k] = 0;
                                            removed++;
                                        }
                                    }
                                    Sleep(1500);
                                } else {
                                    printf("\n");
                                    printf(COLOR_CYAN "Enterキーを押して続ける..." COLOR_RESET);
                                    while (_getch() != KEY_ENTER);
                                }

                                drawn = 1;
                            }
                            count++;
                        }
                    }
                }
            }

            turn = 1;
        }
    }
    
    printf("Enterキーを押して終了...");
    while (_getch() != KEY_ENTER);

    return 0;
}
