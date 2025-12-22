// コンソール版オセロ
#include <array>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr int BOARD_SIZE = 8;
constexpr const char* RESET = "\033[0m";
constexpr const char* TILE_BLACK = "\033[48;5;0m  \033[0m";
constexpr const char* TILE_WHITE = "\033[48;5;15m  \033[0m";
constexpr const char* TILE_EMPTY = ". ";

enum class Disc { Empty = 0, Black = 1, White = -1 };

using Board = std::array<std::array<Disc, BOARD_SIZE>, BOARD_SIZE>;

Disc opposite(Disc d) {
    if (d == Disc::Black) return Disc::White;
    if (d == Disc::White) return Disc::Black;
    return Disc::Empty;
}

bool in_bounds(int r, int c) {
    return r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE;
}

const std::array<std::pair<int, int>, 8> kDirections{{
    {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1},
}};

Board init_board() {
    Board board{};
    for (auto& row : board) {
        row.fill(Disc::Empty);
    }
    const int mid = BOARD_SIZE / 2;
    board[mid - 1][mid - 1] = Disc::White;
    board[mid][mid] = Disc::White;
    board[mid - 1][mid] = Disc::Black;
    board[mid][mid - 1] = Disc::Black;
    return board;
}

int count_flips_dir(const Board& board, Disc player, int r, int c, int dr, int dc) {
    int cr = r + dr;
    int cc = c + dc;
    int count = 0;
    while (in_bounds(cr, cc) && board[cr][cc] == opposite(player)) {
        count++;
        cr += dr;
        cc += dc;
    }
    if (!in_bounds(cr, cc) || board[cr][cc] != player) return 0;
    return count;
}

bool is_valid_move(const Board& board, Disc player, int r, int c) {
    if (!in_bounds(r, c) || board[r][c] != Disc::Empty) return false;
    for (const auto& dir : kDirections) {
        const int dr = dir.first;
        const int dc = dir.second;
        if (count_flips_dir(board, player, r, c, dr, dc) > 0) return true;
    }
    return false;
}

std::vector<std::pair<int, int>> valid_moves(const Board& board, Disc player) {
    std::vector<std::pair<int, int>> moves;
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            if (is_valid_move(board, player, r, c)) {
                moves.emplace_back(r, c);
            }
        }
    }
    return moves;
}

void apply_move(Board& board, Disc player, int r, int c) {
    board[r][c] = player;
    for (const auto& dir : kDirections) {
        const int dr = dir.first;
        const int dc = dir.second;
        int flips = count_flips_dir(board, player, r, c, dr, dc);
        int cr = r + dr;
        int cc = c + dc;
        for (int i = 0; i < flips; ++i) {
            board[cr][cc] = player;
            cr += dr;
            cc += dc;
        }
    }
}

std::pair<int, int> score(const Board& board) {
    int black = 0, white = 0;
    for (const auto& row : board) {
        for (Disc d : row) {
            if (d == Disc::Black) black++;
            else if (d == Disc::White) white++;
        }
    }
    return {black, white};
}

bool board_full(const Board& board) {
    for (const auto& row : board) {
        for (Disc d : row) {
            if (d == Disc::Empty) return false;
        }
    }
    return true;
}

std::string player_label(Disc d) {
    return d == Disc::Black ? "黒(B)" : "白(W)";
}

std::string tile_for_disc(Disc d) {
    if (d == Disc::Black) return TILE_BLACK;
    if (d == Disc::White) return TILE_WHITE;
    return TILE_EMPTY;
}

void print_board(const Board& board) {
    std::cout << "   ";
    for (int c = 0; c < BOARD_SIZE; ++c) {
        std::cout << c + 1 << ' ';
    }
    std::cout << "\n";
    for (int r = 0; r < BOARD_SIZE; ++r) {
        std::cout << r + 1 << "  ";
        for (int c = 0; c < BOARD_SIZE; ++c) {
            std::cout << tile_for_disc(board[r][c]) << ' ';
        }
        std::cout << "\n";
    }
}

}  // namespace

int main() {
    Board board = init_board();
    Disc current = Disc::Black;
    bool quit = false;
    while (!quit) {
        auto moves = valid_moves(board, current);
        auto opponent_moves = valid_moves(board, opposite(current));

        if (moves.empty() && opponent_moves.empty()) break;
        if (board_full(board)) break;

        std::cout << "\n";
        print_board(board);
        auto s = score(board);
        int b = s.first;
        int w = s.second;
        std::cout << "黒(B): " << b << "  白(W): " << w << "\n";

        if (moves.empty()) {
            std::cout << player_label(current) << " は合法手なし -> パスします。\n";
            current = opposite(current);
            continue;
        }

        std::cout << player_label(current)
                  << " の手番です。行 列 を 1-8 で入力 (例: 3 4)。パス=pass, 終了=quit: ";
        std::string line;
        if (!std::getline(std::cin, line)) break;
        if (line == "quit") {
            quit = true;
            break;
        }
        if (line == "pass") {
            if (moves.empty()) {
                current = opposite(current);
                continue;
            } else {
                std::cout << "合法手があるのでパスできません。\n";
                continue;
            }
        }

        std::istringstream iss(line);
        int r_in = 0, c_in = 0;
        if (!(iss >> r_in >> c_in)) {
            std::cout << "入力を解釈できませんでした。もう一度入力してください。\n";
            continue;
        }
        int r = r_in - 1;
        int c = c_in - 1;
        if (!in_bounds(r, c) || !is_valid_move(board, current, r, c)) {
            std::cout << "その手は打てません。合法手を選んでください。\n";
            continue;
        }
        apply_move(board, current, r, c);
        current = opposite(current);
    }

    std::cout << "\n最終結果:\n";
    print_board(board);
    auto s = score(board);
    int b = s.first;
    int w = s.second;
    std::cout << "黒(B): " << b << "  白(W): " << w << "\n";
    if (b > w) {
        std::cout << "黒の勝ち！\n";
    } else if (w > b) {
        std::cout << "白の勝ち！\n";
    } else {
        std::cout << "引き分け。\n";
    }
    return 0;
}
