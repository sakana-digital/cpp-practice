
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    int rank; /* 0-12: A-K, 13: Joker */
    int suit; /* 0-3 for suits, 4 for Joker */
} Card;

typedef struct {
    const char *title;
    const char *rule;
    const char *user;
    const char *cpu;
    const char *result;
    const char *card;
    const char *index;
    const char *suit_red;
    const char *suit_black;
    const char *reset;
} Colors;

static int enable_vt_mode(void) {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) {
        return 0;
    }
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) {
        return 0;
    }
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    if (!SetConsoleMode(hOut, dwMode)) {
        return 0;
    }
#endif
    return 1;
}

static Colors init_colors(void) {
    Colors c = {"", "", "", "", "", "", "", "", "", ""};
    if (enable_vt_mode()) {
        c.title = "\x1b[36;1m";   /* bright cyan */
        c.rule = "\x1b[35;1m";    /* bright magenta */
        c.user = "\x1b[32;1m";    /* bright green */
        c.cpu = "\x1b[33;1m";     /* bright yellow */
        c.result = "\x1b[34;1m";  /* bright blue */
        c.card = "\x1b[36m";      /* cyan */
        c.index = "\x1b[37;1m";   /* bright white */
        c.suit_red = "\x1b[31;1m";
        c.suit_black = "\x1b[37m";
        c.reset = "\x1b[0m";
    }
    return c;
}

static const char *rank_label(int rank) {
    static const char *labels[] = {"A", "2", "3", "4", "5", "6", "7",
                                   "8", "9", "10", "J", "Q", "K", "Joker"};
    return labels[rank];
}

static const char *suit_name(int suit) {
    switch (suit) {
    case 0:
        return "ハート";
    case 1:
        return "ダイヤ";
    case 2:
        return "クラブ";
    case 3:
        return "スペード";
    default:
        return "";
    }
}

static void print_card(Card card) {
    if (card.rank == 13) {
        printf("Joker");
    } else {
        printf("%s(%s)", rank_label(card.rank), suit_name(card.suit));
    }
}

static void print_divider(const Colors *c, const char *title, const char *color) {
    printf("\n%s========== %s ==========%s\n", color, title, c->reset);
}

static void shuffle(Card *deck, int size) {
    for (int i = size - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}

static void remove_pairs(Card *hand, int *count, int verbose) {
    int freq[13] = {0};
    for (int i = 0; i < *count; ++i) {
        if (hand[i].rank <= 12) {
            freq[hand[i].rank]++;
        }
    }

    Card new_hand[53];
    int kept[13] = {0};
    int new_count = 0;
    int removed = 0;

    for (int i = 0; i < *count; ++i) {
        if (hand[i].rank == 13) {
            new_hand[new_count++] = hand[i];
            continue;
        }
        int rank = hand[i].rank;
        int keep_limit = freq[rank] % 2; /* keep 1 if odd */
        if (kept[rank] < keep_limit) {
            new_hand[new_count++] = hand[i];
            kept[rank]++;
        } else {
            removed++;
        }
    }

    if (verbose && removed > 0) {
        printf("%d枚のペアを捨てました。\n", removed);
    }

    for (int i = 0; i < new_count; ++i) {
        hand[i] = new_hand[i];
    }
    *count = new_count;
}

static void deal(Card *deck, Card *player, int *p_count, Card *cpu, int *c_count) {
    *p_count = 0;
    *c_count = 0;
    for (int i = 0; i < 53; ++i) {
        if (i % 2 == 0) {
            player[(*p_count)++] = deck[i];
        } else {
            cpu[(*c_count)++] = deck[i];
        }
    }
}

static void print_hand_pretty(const Card *hand, int count, const Colors *colors) {
    for (int i = 0; i < count; ++i) {
        const char *rank = (hand[i].rank == 13) ? "JK" : rank_label(hand[i].rank);
        const char *suit = (hand[i].rank == 13) ? " " : suit_name(hand[i].suit);
        const char *suit_col =
            (hand[i].suit == 0 || hand[i].suit == 1) ? colors->suit_red : colors->suit_black;
        char rank_buf[4];
        snprintf(rank_buf, sizeof(rank_buf), "%-2s", rank);

        printf("%s[%02d]%s", colors->index, i + 1, colors->reset);
        printf("%s<%s%2s%s:%s%s%s>%s  ",
               colors->card,
               colors->card, rank_buf, colors->reset,
               suit_col, suit, colors->card,
               colors->reset);
    }
    printf("\n\n");
}

static int read_index(int max) {
    int choice = 0;
    while (1) {
        printf("1〜%d の番号を選んでください: ", max);
        if (scanf("%d", &choice) != 1) {
            /* 入力が数字でない場合の掃除 */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            printf("数字を入力してください。\n");
            continue;
        }
        if (choice >= 1 && choice <= max) {
            break;
        }
        printf("範囲外です。やり直してください。\n");
    }
    return choice - 1; /* 0-based */
}

static Card take_card(Card *hand, int *count, int index) {
    Card picked = hand[index];
    for (int i = index; i < *count - 1; ++i) {
        hand[i] = hand[i + 1];
    }
    (*count)--;
    return picked;
}

int main(void) {
    Card deck[53];
    Card player[53];
    Card cpu[53];
    int p_count = 0;
    int c_count = 0;
    Colors colors = init_colors();

    srand((unsigned int)time(NULL));

    /* デッキ作成 (52枚 + Joker) */
    int idx = 0;
    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 0; rank < 13; ++rank) {
            deck[idx].rank = rank;
            deck[idx].suit = suit;
            idx++;
        }
    }
    deck[idx].rank = 13; /* Joker */
    deck[idx].suit = 4;

    print_divider(&colors, "ルール", colors.rule);
    printf("%s- Jokerを最後まで持っていた側が負け%s\n", colors.rule, colors.reset);
    printf("%s- 同じ数字2枚はすぐに捨てる (スートは無視)%s\n", colors.rule, colors.reset);
    printf("%s- プレイヤーとCPUが交互に1枚引き合う%s\n", colors.rule, colors.reset);

    shuffle(deck, 53);
    deal(deck, player, &p_count, cpu, &c_count);

    print_divider(&colors, "準備中", colors.title);
    printf("%sペアを捨てています...%s\n", colors.title, colors.reset);
    remove_pairs(player, &p_count, 0);
    remove_pairs(cpu, &c_count, 0);

    print_divider(&colors, "ゲーム開始", colors.title);

    while (p_count > 0 && c_count > 0) {
        print_divider(&colors, "あなたの番", colors.user);
        printf("%sあなたの手札 (%d枚):%s\n", colors.user, p_count, colors.reset);
        print_hand_pretty(player, p_count, &colors);
        printf("相手の手札は %d 枚です。\n", c_count);

        printf("あなたの番です。相手のカードから1枚引きます。\n");
        int player_choice = read_index(c_count);
        Card drawn = take_card(cpu, &c_count, player_choice);
        printf("引いたカード: ");
        print_card(drawn);
        printf("\n");

        player[p_count++] = drawn;
        remove_pairs(player, &p_count, 1);

        if (p_count == 0 || c_count == 0) {
            break;
        }

        print_divider(&colors, "相手の番", colors.cpu);
        printf("%s相手があなたの手札から1枚引きます。%s\n", colors.cpu, colors.reset);
        int cpu_choice = rand() % p_count;
        Card stolen = take_card(player, &p_count, cpu_choice);
        cpu[c_count++] = stolen;
        printf("相手がカードを引きました。\n");
        remove_pairs(cpu, &c_count, 0);
    }

    print_divider(&colors, "結果", colors.result);
    if (p_count == 0) {
        printf("%sあなたの勝ちです！%s\n", colors.user, colors.reset);
    } else {
        printf("%s相手の勝ちです。ババをつかまされました。%s\n", colors.cpu, colors.reset);
    }

    return 0;
}
