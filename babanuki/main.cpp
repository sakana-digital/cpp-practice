/* ジジ抜き・ババ抜き */

#include <stdio.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13

int main(void)
{
    int gamemode;
    int selected = 0;
    int key;

    system("cls");

    /* 開始時のメニュー */
    printf("~~（お手製）　ババ抜き・ジジ抜き　ゲームへようこそ ~~\n\n");
    Sleep(1000);
    printf("どちらを遊ぶか選択してください！\n\n");
    Sleep(500);
    printf(">> ババ抜き\n");
    printf("   ジジ抜き\n");
    printf("\n矢印キー: 選択\nEnter: 決定\n");

    while (1) {
        key = _getch();

        if (key == 0 || key == 0xE0) {
            key = _getch();

            if (key == KEY_UP) {
                selected = 0;

                system("cls");

                printf("~~（お手製）　ババ抜き・ジジ抜き　ゲームへようこそ ~~\n\nどちらを遊ぶか選択してください！\n\n");
                printf(">> ババ抜き\n");
                printf("   ジジ抜き\n");
                printf("\n矢印キー: 選択\nEnter: 決定\n");
            } else if (key == KEY_DOWN) {
                selected = 1;

                system("cls");

                printf("~~（お手製）　ババ抜き・ジジ抜き　ゲームへようこそ ~~\n\nどちらを遊ぶか選択してください！\n\n");
                printf("   ババ抜き\n");
                printf(">> ジジ抜き\n");
                printf("\n矢印キー: 選択\nEnter: 決定\n");
            }
        } else if (key == KEY_ENTER) {
            gamemode = selected;

            break;
        }
    }

    int i, j, k;
    int cards[13][4], joker;
    int player_count, cpu_count;
    int removed_card, removed_suit;

    system("cls");

    srand((unsigned)time(NULL));

    /* 0: 捨て札, 1: 自分, 2: CPU */
    for (i = 0; i < 13; i++) {
        for (j = 0; j < 4; j++) {
            cards[i][j] = 0;
        }
    }

    /* カードを配る */
    for (i = 0; i < 13; i++) {
        for (j = 0; j < 4; j++) {
            if (rand() % 2 == 0) {
                cards[i][j] = 1;
            } else {
                cards[i][j] = 2;
            }
        }
    }

    if (gamemode == 0) {
        /* ババ抜き */
        printf("ババ抜きを開始します！\n\n");

        joker = (rand() % 2 == 0) ? 1 : 2;

        Sleep(1000);

        if (joker == 1) {
            printf("あなたにジョーカーが配られました！\n\n");
        } else {
            printf("CPUにジョーカーが配られました！\n\n");
        }

        /* ジジ抜き用 */
        removed_card = -1;
        removed_suit = -1;

        Sleep(500);

        printf("Enterキーを押して続ける...");
        while (_getch() != KEY_ENTER);
    } else { /* ジジ抜き */
        printf("ジジ抜きを開始します！\n\n");

        /* ジジ決め */
        removed_card = rand() % 13;
        removed_suit = rand() % 4;
        cards[removed_card][removed_suit] = 0;
        joker = 0;

        printf("ジジが決まりました...\n");
        Sleep(1000);
    }

    /* ペア消し */
    system("cls");
    printf("最初の手札からペアを消します...\n\n");
    Sleep(1000);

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

    printf("ペアを消しました！\n\n");
    Sleep(1000);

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
            printf("========================================\n");
            printf("   あなたの勝ちです！\n");
            printf("========================================\n");

            if (gamemode == 1) {
                printf("\n除外されていたカードは...\n");
                char* suit;
                if (removed_suit == 0) suit = "Spade";
                else if (removed_suit == 1) suit = "Heart";
                else if (removed_suit == 2) suit = "Diamond";
                else suit = "Club";

                if (removed_card == 0) printf("%s の A でした！\n", suit);
                else if (removed_card < 10) printf("%s の %d でした！\n", suit, removed_card + 1);
                else if (removed_card == 10) printf("%s の Jack でした！\n", suit);
                else if (removed_card == 11) printf("%s の Queen でした！\n", suit);
                else if (removed_card == 12) printf("%s の King でした！\n", suit);
            }

            break;
        }
        if (cpu_count == 0 && joker != 2) {
            system("cls");
            printf("========================================\n");
            printf("   CPUの勝ちです！\n");
            printf("========================================\n");

            /* ジジを表示 */
            if (gamemode == 1) {
                printf("\n除外されていたカードは...\n");
                char* suit;
                if (removed_suit == 0) suit = "Spade";
                else if (removed_suit == 1) suit = "Heart";
                else if (removed_suit == 2) suit = "Diamond";
                else suit = "Club";

                if (removed_card == 0) printf("%s の A でした！\n", suit);
                else if (removed_card < 10) printf("%s の %d でした！\n", suit, removed_card + 1);
                else if (removed_card == 10) printf("%s の Jack でした！\n", suit);
                else if (removed_card == 11) printf("%s の Queen でした！\n", suit);
                else if (removed_card == 12) printf("%s の King でした！\n", suit);
            }

            break;
        }

        /* プレイ画面 */
        system("cls");
        printf("========================================\n");
        printf("  あなたの手札: %d枚  |  CPUの手札: %d枚\n", player_count, cpu_count);
        printf("========================================\n\n");

        /* 自分 */
        printf("【あなたの手札】\n");
        for (i = 0; i < 13; i++) {
            for (j = 0; j < 4; j++) {
                if (cards[i][j] == 1) {
                    char* suit;
                    if (j == 0) suit = "スペード";
                    else if (j == 1) suit = "ハート";
                    else if (j == 2) suit = "ダイヤ";
                    else suit = "クラブ";

                    if (i == 0) printf("%s-A(1)  ", suit);
                    else if (i < 10) printf("%s-%d  ", suit, i + 1);
                    else if (i == 10) printf("%s-Jack  ", suit);
                    else if (i == 11) printf("%s-Queen  ", suit);
                    else if (i == 12) printf("%s-King  ", suit);
                }
            }
        }

        if (gamemode == 0 && joker == 1) {
            printf("Joker");
        }

        printf("\n\n");

        /* カード選択 */
        if (turn == 1) {
            printf("--- あなたのターン ---\n");
            printf("CPUの手札からカードを1枚引きます...\n\n");
            int choice;
            printf("1から%dまでの数字を入力してカードを選んでください: ", cpu_count);
            scanf("%d", &choice);

            while (choice < 1 || choice > cpu_count) {
                printf("無効な入力です。1から%dまでの数字を入力してください: ", cpu_count);
                scanf("%d", &choice);
            }
            int drawn = 0;
            int target = choice - 1;

            /* ジョーカー */
            if (gamemode == 0 && joker == 2 && target == cpu_count - 1) {
                printf("\n\nジョーカーを引きました！\n\n");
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

                                /* 引いたカード表示 */
                                char* suit;
                                if (j == 0) suit = "Spade";
                                else if (j == 1) suit = "Heart";
                                else if (j == 2) suit = "Diamond";
                                else suit = "Club";

                                printf("\n\n");
                                if (i == 0) printf("%s の A を引きました！\n", suit);
                                else if (i < 10) printf("%s の %d を引きました！\n", suit, i + 1);
                                else if (i == 10) printf("%s の Jack を引きました！\n", suit);
                                else if (i == 11) printf("%s の Queen を引きました！\n", suit);
                                else if (i == 12) printf("%s の King を引きました！\n", suit);

                                /* ペアチェック */
                                int pair_count = 0;
                                for (k = 0; k < 4; k++) {
                                    if (cards[i][k] == 1) pair_count++;
                                }

                                if (pair_count >= 2) {
                                    printf("ペアができました！捨てます。\n\n");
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
                                    printf("Enterキーを押して続ける...");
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
            printf("--- CPUのターン ---\n");
            printf("CPUがあなたの手札からカードを引きます...\n\n");
            printf("Enterキーを押して続ける...");
            while (_getch() != KEY_ENTER);

            /* プレイヤーの手札からランダムに1枚引く */
            int drawn = 0;

            /* まずジョーカーチェック */
            if (gamemode == 0 && joker == 1 && player_count > 0 && rand() % (player_count) == 0) {
                printf("\n\nCPUがジョーカーを引きました！\n\n");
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

                                printf("\n\nCPUがカードを引きました。\n");

                                /* ペアチェック */
                                int pair_count = 0;
                                for (k = 0; k < 4; k++) {
                                    if (cards[i][k] == 2) pair_count++;
                                }

                                if (pair_count >= 2) {
                                    printf("CPUがペアを捨てました。\n\n");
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
                                    printf("Enterキーを押して続ける...");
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

    printf("\nゲーム終了！\n");
    printf("Enterキーを押して終了...");
    while (_getch() != KEY_ENTER);

    return 0;
}
