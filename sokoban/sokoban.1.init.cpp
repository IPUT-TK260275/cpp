#include <ncurses.h>
#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;



void start_curses(); // Curses モードを開始する関数
void end_curses();   // Curses モードを終了する関数

//// 本授業でスクリーン制御用に使う関数7種

// キーボードから打鍵された文字を返す
int read_key();
// 返り値は，文字キーの場合は対応する文字リテラル 'a', 'b', ... と等しくなる．
// 上下左右キーの場合は KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT と等しくなる．

// スクリーン座標 (x, y) に文字 c を色ペア番号 color_pair_id の文字色/背景色で印字する
void put_char(int x, int y, int c, int color_pair_id);
// スクリーン座標の原点 (0, 0) はスクリーン左上の文字位置．
// 本授業では原点から右に向かうのがx軸，下に向かうのがy軸と考える．

// スクリーン座標 (x, y) に文字列 text を色ペア番号 color_pair_id の文字色/背景色で印字する
void put_text(int x, int y, string text, int color_pair_id);

// スクリーン横幅を返す
int get_width();

// スクリーン縦幅を返す
int get_height();

// 色ペア (char_color, background_color) を色ペア番号 id に割り当てる
void set_color_pair(int id, int char_color, int background_color);

// デフォルトの色ペアを色ペア番号 color_pair_id の文字色/背景色で設定する
void set_default_color_pair(int color_pair_id);

// スクリーン全体をデフォルトの色ペアの背景色で塗り潰す
void clear_screen();





//// 自作の関数の定義

void display_board(vector<vector<char>> board) {
    // board の内容(文字データのvectorのvector)を描画する．
    // 以下は描画の例：
    put_char(0, 0, 'H', 1);
    put_char(1, 0, 'E', 1);
    put_char(1, 1, 'L', 1);
    put_char(1, 2, 'L', 1);
    put_char(2, 2, 'O', 1);

}

bool is_completed(vector<vector<char>> board) {
    // board の内容（文字データのvectorのvector）がクリア
    // 状態であれば true を，そうでなければ false を返す．

    return false;
}

void show_clear_message() {
    // CLEARの文字をボードの下に描画する．


}

int main() {
    cout << unitbuf << boolalpha;

    // Curses Mode 開始
    start_curses();

    // 色設定： 自分で好きな色ペアを好きなだけ登録する．
    // 基本的な色は black, red, green, yellow, blue, magenta, cyan, white の8つ．
    // 色を表すための変数 COLOR_BLACK, COLOR_RED などが利用できる．
    set_color_pair(1, COLOR_WHITE, COLOR_BLACK);
    set_default_color_pair(1);
    clear_screen();

    //////// メインの処理開始

    int player_x = 1;
    int player_y = 2;
    vector<vector<char>> board = {
        {'#', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', ' ', ' ', '#'},
        {'#', 'S', ' ', 'O', '+', '#'},
        {'#', ' ', '+', 'O', ' ', '#'},
        {'#', '#', '#', '#', '#', '#'},
    };

    int key;
    while (true) {
        display_board(board); // 盤面の描画
        if (is_completed(board)) {
            show_clear_message();
            key = read_key();
            break;
        }
        key = read_key();
        if (key == KEY_UP) {
            // 上キーが押された際の処理

        }
        else if (key == KEY_DOWN) {
            // 下キーが押された際の処理

        }
        else if (key == KEY_LEFT) {
            // 左キーが押された際の処理

        }
        else if (key == KEY_RIGHT) {
            // 右キーが押された際の処理

        }
        else if (key == 'q') {
            // q キーが押されたら終了する．
            break;
        }
    }

    ///////// メインの処理終了

    // Curses Mode 終了
    end_curses();
    return 0;
}





//// 以下には変更を加えないこと．

// Curses モードを開始する
void start_curses() {
    initscr();
    start_color();
    if (!has_colors()) {
        endwin();
        cout  << "Your terminal does not support colors.\n";
        exit(1);
    }
    keypad(stdscr, true);
    cbreak();
    nodelay(stdscr, false);
    curs_set(0);
    noecho();
}

// Curses モードを終了する
void end_curses() { endwin(); }

// キーボードから打鍵された文字を返す
int read_key() { return getch(); }

// 指定した文字を指定した位置に指定した色で印字する
void put_char(int x, int y, int c, int color_pair_id) {
    // 座標 (x, y) に文字 c を色ペア番号 color_pair_id の色で印字する
    attron(COLOR_PAIR(color_pair_id));
    mvaddch(y, x, c);
    attroff(COLOR_PAIR(color_pair_id));
}

// 指定した文字列を指定した位置に指定した色で印字する
void put_text(int x, int y, string text, int color_pair_id) {
    // 座標 (x, y) に文字列 text を色ペア番号 color_pair_id の色で印字する
    attron(COLOR_PAIR(color_pair_id));
    mvaddstr(y, x, text.c_str());
    attroff(COLOR_PAIR(color_pair_id));
}

// スクリーン横幅を返す
int get_width() { return COLS; }

// スクリーン縦幅を返す
int get_height() { return LINES; }

// 色ペア (char_color, background_color) を色ペア番号 id に割り当てる
void set_color_pair(int id, int char_color, int background_color) {
    init_pair(id, char_color, background_color);
}

// デフォルトの色ペアを設定済みの色ペア番号で設定する
void set_default_color_pair(int color_pair_id) {
    bkgd(COLOR_PAIR(color_pair_id));
}

// スクリーン全体をデフォルトの色ペアで消去する
void clear_screen() { clear(); refresh(); }
