#define NOMINMAX
#include <windows.h>
#include <array>
#include <cctype>
#include <cstdlib>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "Classes.h"

// ============================================================================
// واجهة بسيطة ومتكاملة (Win32) لتشغيل كل الألعاب الموجودة في Classes.h
// بدون تعديل أي كلاس في الـ Framework أو الألعاب، وباستخدام GameEngine مباشرة.
// ============================================================================

namespace {

// معرّفات عناصر التحكم في النافذة
constexpr int ID_COMBO_GAME      = 10;
constexpr int ID_BTN_START       = 11;
constexpr int ID_COMBO_P1_TYPE   = 12;
constexpr int ID_COMBO_P2_TYPE   = 13;
constexpr int ID_EDIT_SYMBOL     = 14; // لإدخال رقم (Numerical) أو حرف (Word XO)
constexpr int ID_EDIT_FROM_X     = 15; // لإدخال oldx في لعبة 4x4 XO
constexpr int ID_EDIT_FROM_Y     = 16; // لإدخال oldy في لعبة 4x4 XO
constexpr int ID_BTN_SUBMIT_MOVE = 17; // لتنفيذ حركة لو اللعبة محتاجة رمز/إحداثي إضافي
constexpr int ID_CELL_BASE       = 200; // أزرار الخلايا تبدأ من 200

// بيانات اللعبة الحالية بصورة موحدة سواء كانت char أو int
struct CurrentSession {
    int game_index = 0; // 0..12 حسب القائمة المنسدلة

    // لو اللعبة char (الألعاب 1 إلى 12 ما عدا Numerical XO)
    std::shared_ptr<bgf::Board<char>> char_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> char_players;
    std::unique_ptr<bgf::GameEngine<char>> char_engine;

    // لو اللعبة int (رقم 0: Numerical XO)
    bool is_numeric = false;
    std::shared_ptr<NXOBoard> int_board;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> int_players;
    std::unique_ptr<bgf::GameEngine<int>> int_engine;

    void reset() {
        char_engine.reset();
        char_board.reset();
        char_players = {nullptr, nullptr};

        int_engine.reset();
        int_board.reset();
        int_players = {nullptr, nullptr};
        is_numeric = false;
    }

    bool is_over() const {
        if (is_numeric) {
            return !int_engine || int_engine->get_status() != bgf::GameStatus::IN_PROGRESS;
        }
        return !char_engine || char_engine->get_status() != bgf::GameStatus::IN_PROGRESS;
    }

    std::string status_message() const {
        if (is_numeric) {
            return int_engine ? int_engine->get_status_message() : "";
        }
        return char_engine ? char_engine->get_status_message() : "";
    }

    std::string current_turn_text() const {
        if (is_numeric) {
            if (!int_engine) return "";
            const auto& p = int_engine->get_current_player();
            int turn_num = (int_engine->get_board().get_n_moves() % 2 == 0) ? 1 : 2;
            std::string parity = (turn_num == 1) ? "ODD (1,3,5,7,9)" : "EVEN (2,4,6,8)";
            return "Turn: " + p.get_name() + " (Player " + std::to_string(turn_num) + " - " + parity + ")";
        }
        if (!char_engine) return "";
        const auto& p = char_engine->get_current_player();
        return "Turn: " + p.get_name() + " [" + std::string(1, p.get_symbol()) + "]";
    }

    bool is_current_human() const {
        if (is_numeric) {
            return int_engine && int_engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
        }
        return char_engine && char_engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }
};

// عناصر الواجهة العالمية للنافذة البسيطة
HWND g_hwnd          = nullptr;
HWND g_comboGame     = nullptr;
HWND g_comboP1       = nullptr;
HWND g_comboP2       = nullptr;
HWND g_editSymbol    = nullptr;
HWND g_editFromX     = nullptr;
HWND g_editFromY     = nullptr;
HWND g_lblStatus     = nullptr;
HWND g_lblExtra      = nullptr;
HFONT g_cellFont     = nullptr;
HFONT g_uiFont       = nullptr;
std::vector<HWND> g_cellButtons;
CurrentSession g_session;

// قائمة الألعاب الـ 13 بنفس ترتيب maintest.cpp
const char* kGamesList[] = {
    "1. Numerical XO (3x3)",
    "2. Infinity XO (3x3)",
    "3. SUS XO (3x3)",
    "4. Four-in-a-Row (6x7)",
    "5. 5x5 XO",
    "6. Word XO (3x3)",
    "7. Not / Misere XO (3x3)",
    "8. Diamond XO (7x7)",
    "9. 4x4 Moving XO",
    "10. Pyramid XO (3x5)",
    "11. Obstacles XO (6x6)",
    "12. Ultimate XO (9x9)",
    "13. Memory XO (3x3)"
};
constexpr int kGamesCount = sizeof(kGamesList) / sizeof(kGamesList[0]);

// تحويل نوع اللاعب من ComboBox إلى PlayerType
bgf::PlayerType index_to_player_type(int idx) {
    if (idx == 1) return bgf::PlayerType::RANDOM;
    if (idx == 2) return bgf::PlayerType::AI;
    return bgf::PlayerType::HUMAN;
}

// إنشاء لاعب من نوع char حسب اللعبة
std::shared_ptr<bgf::Player<char>> make_char_player(int game_idx, const std::string& label, char default_sym, bgf::PlayerType type) {
    // في Word XO الرمز يحدده اللاعب حرفاً، وفي SUS الرمزان S و U
    char sym = default_sym;
    if (game_idx == 2) { // SUS
        sym = (label == "Player 1") ? 'S' : 'U';
    }

    if (type == bgf::PlayerType::RANDOM) {
        return std::make_shared<bgf::RandomPlayer<char>>(label + " (Random)", sym);
    }

    if (type == bgf::PlayerType::AI) {
        switch (game_idx) {
            case 2:  return std::make_shared<SUSMinimaxPlayer>(label + " (AI)", sym);
            case 3:  return std::make_shared<FourMinimaxPlayer>(label + " (AI)", sym);
            case 4:  return std::make_shared<_5XOMinimaxPlayer>(label + " (AI)", sym);
            case 5:  return std::make_shared<WordMinimaxPlayer>(label + " (AI)", char{});
            case 6:  return std::make_shared<NotXOMinimaxPlayer>(label + " (AI)", sym);
            case 7:  return std::make_shared<DXOMinimaxPlayer>(label + " (AI)", sym);
            case 8:  return std::make_shared<_4XOMinimaxPlayer>(label + " (AI)", sym);
            case 9:  return std::make_shared<PyramidXOMinimaxPlayer>(label + " (AI)", sym);
            default:
                // لو لعبة مفيش ليها Minimax في Classes.h نرجع لـ Random كبديل آمن
                return std::make_shared<bgf::RandomPlayer<char>>(label + " (RandAI)", sym);
        }
    }

    return std::make_shared<bgf::Player<char>>(label, sym, bgf::PlayerType::HUMAN);
}

// إنشاء لاعب من نوع int للعبة Numerical XO
std::shared_ptr<bgf::Player<int>> make_int_player(const std::string& label, bgf::PlayerType type) {
    if (type == bgf::PlayerType::RANDOM) {
        return std::make_shared<bgf::RandomPlayer<int>>(label + " (Random)", int{});
    }
    return std::make_shared<bgf::Player<int>>(label, int{}, bgf::PlayerType::HUMAN);
}

// تدمير أزرار الشبكة القديمة وإعادة إنشائها حسب أبعاد اللوحة الجديدة
void rebuild_grid_buttons(int rows, int cols) {
    for (HWND btn : g_cellButtons) {
        if (btn) DestroyWindow(btn);
    }
    g_cellButtons.clear();

    const int startX = 20;
    const int startY = 145;
    int cellSize = (rows > 6 || cols > 7) ? 40 : 54;
    int gap = 4;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int id = ID_CELL_BASE + r * cols + c;
            HWND btn = CreateWindowA(
                "BUTTON", "",
                WS_VISIBLE | WS_CHILD | BS_CENTER | BS_VCENTER,
                startX + c * (cellSize + gap),
                startY + r * (cellSize + gap),
                cellSize, cellSize,
                g_hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr
            );
            SendMessageA(btn, WM_SETFONT, (WPARAM)g_cellFont, TRUE);
            g_cellButtons.push_back(btn);
        }
    }

    // تحديث نص التوضيح حسب اللعبة الحالية
    std::string hint = "Click a cell to play.";
    if (g_session.game_index == 0) {
        hint = "Numerical: put odd (P1) / even (P2) in 'Sym/Num' box, then click cell.";
    } else if (g_session.game_index == 5) {
        hint = "Word XO: type 1 letter (A-Z) in 'Sym/Num' box, then click cell.";
    } else if (g_session.game_index == 8) {
        hint = "4x4 XO: put FromX, FromY in boxes, then click target cell.";
    }
    SetWindowTextA(g_lblExtra, hint.c_str());
}

// تحديث نصوص الأزرار وحالة اللعبة بعد كل حركة
void refresh_ui(bool show_end_popup = false) {
    int rows = 0, cols = 0;
    bool over = g_session.is_over();

    if (g_session.is_numeric && g_session.int_board) {
        const auto& mat = g_session.int_board->get_display_matrix();
        rows = static_cast<int>(mat.size());
        cols = rows > 0 ? static_cast<int>(mat[0].size()) : 0;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                HWND btn = g_cellButtons[r * cols + c];
                int val = mat[r][c];
                std::string txt = (val == 0) ? "" : std::to_string(val);
                SetWindowTextA(btn, txt.c_str());
                EnableWindow(btn, !over && val == 0);
            }
        }
    } else if (g_session.char_board) {
        const auto& mat = g_session.char_board->get_display_matrix();
        rows = static_cast<int>(mat.size());
        cols = rows > 0 ? static_cast<int>(mat[0].size()) : 0;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                HWND btn = g_cellButtons[r * cols + c];
                char ch = mat[r][c];
                std::string txt = "";

                if (g_session.game_index == 12) {
                    // Memory XO: إخفاء الرموز بعد وضعها كما في MemoryXOConsole
                    txt = (ch == ' ') ? "" : "#";
                } else {
                    txt = (ch == ' ' || ch == '\0') ? "" : std::string(1, ch);
                }

                SetWindowTextA(btn, txt.c_str());
                EnableWindow(btn, !over);
            }
        }
    }

    if (over) {
        std::string msg = g_session.status_message();
        SetWindowTextA(g_lblStatus, msg.c_str());
        if (show_end_popup && !msg.empty()) {
            MessageBoxA(g_hwnd, msg.c_str(), "Game Over", MB_OK | MB_ICONINFORMATION);
        }
    } else {
        SetWindowTextA(g_lblStatus, g_session.current_turn_text().c_str());
    }
}

// تشغيل أدوار الكمبيوتر/الـ AI المتتالية لو كان دورهم الحالي
void run_ai_turns_if_needed() {
    if (g_session.is_numeric) {
        while (g_session.int_engine &&
               g_session.int_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
               !g_session.is_current_human()) {
            if (!g_session.int_engine->step_ai()) break;
        }
    } else {
        while (g_session.char_engine &&
               g_session.char_engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
               !g_session.is_current_human()) {
            if (!g_session.char_engine->step_ai()) break;
        }
    }
}

// بدء لعبة جديدة حسب الاختيارات الحالية
void start_selected_game() {
    g_session.reset();

    int g_idx = (int)SendMessageA(g_comboGame, CB_GETCURSEL, 0, 0);
    if (g_idx < 0) g_idx = 0;
    g_session.game_index = g_idx;

    bgf::PlayerType t1 = index_to_player_type((int)SendMessageA(g_comboP1, CB_GETCURSEL, 0, 0));
    bgf::PlayerType t2 = index_to_player_type((int)SendMessageA(g_comboP2, CB_GETCURSEL, 0, 0));

    if (g_idx == 0) {
        // 1. Numerical XO (int)
        g_session.is_numeric = true;
        g_session.int_board = std::make_shared<NXOBoard>();
        g_session.int_players = {
            make_int_player("Player 1", t1),
            make_int_player("Player 2", t2)
        };
        g_session.int_engine = std::make_unique<bgf::GameEngine<int>>(
            g_session.int_board, g_session.int_players, nullptr
        );
        rebuild_grid_buttons(3, 3);
        run_ai_turns_if_needed();
        refresh_ui(true);
        return;
    }

    // بقية الألعاب (char)
    switch (g_idx) {
        case 1:  g_session.char_board = std::make_shared<IXOBoard>(); break;
        case 2:  g_session.char_board = std::make_shared<SUSXOBoard>(); break;
        case 3:  g_session.char_board = std::make_shared<FourXOBoard>(); break;
        case 4:  g_session.char_board = std::make_shared<_5XOBoard>(); break;
        case 5:  g_session.char_board = std::make_shared<WordXOBoard>(); break;
        case 6:  g_session.char_board = std::make_shared<NotXOBoard>(); break;
        case 7:  g_session.char_board = std::make_shared<DXOBoard>(); break;
        case 8:  g_session.char_board = std::make_shared<_4XOBoard>(); break;
        case 9:  g_session.char_board = std::make_shared<PyramidXOBoard>(); break;
        case 10: g_session.char_board = std::make_shared<ObstaclesXOBoard>(); break;
        case 11: g_session.char_board = std::make_shared<UltimateXOBoard>(); break;
        case 12: g_session.char_board = std::make_shared<MemoryXOBoard>(); break;
        default: g_session.char_board = std::make_shared<IXOBoard>(); break;
    }

    char sym1 = (g_idx == 2) ? 'S' : 'X';
    char sym2 = (g_idx == 2) ? 'U' : 'O';

    g_session.char_players = {
        make_char_player(g_idx, "Player 1", sym1, t1),
        make_char_player(g_idx, "Player 2", sym2, t2)
    };
    g_session.char_engine = std::make_unique<bgf::GameEngine<char>>(
        g_session.char_board, g_session.char_players, nullptr
    );

    rebuild_grid_buttons(g_session.char_board->get_rows(), g_session.char_board->get_columns());
    run_ai_turns_if_needed();
    refresh_ui(true);
}

// قراءة نص من EditBox
std::string get_edit_text(HWND hEdit) {
    char buf[64] = {0};
    GetWindowTextA(hEdit, buf, sizeof(buf));
    return std::string(buf);
}

// تنفيذ حركة لاعب بشري على الخلية (row, col)
void handle_cell_click(int row, int col) {
    if (g_session.is_over() || !g_session.is_current_human()) return;

    bool accepted = false;

    if (g_session.is_numeric && g_session.int_engine) {
        std::string s_val = get_edit_text(g_editSymbol);
        int num = std::atoi(s_val.c_str());
        accepted = g_session.int_engine->submit_move(bgf::Move<int>(row, col, num));
    } else if (g_session.char_engine) {
        char sym = g_session.char_engine->get_current_player().get_symbol();

        if (g_session.game_index == 5) {
            // Word XO: يأخذ الحرف من خانة Sym/Num
            std::string txt = get_edit_text(g_editSymbol);
            if (txt.empty()) {
                SetWindowTextA(g_lblStatus, "Enter a letter (A-Z) in Sym/Num box first.");
                return;
            }
            char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(txt[0])));
            accepted = g_session.char_engine->submit_move(bgf::Move<char>(row, col, letter));
        } else if (g_session.game_index == 8) {
            // 4x4 XO: يأخذ الإحداثي القديم من FromX و FromY
            int from_x = std::atoi(get_edit_text(g_editFromX).c_str());
            int from_y = std::atoi(get_edit_text(g_editFromY).c_str());
            accepted = g_session.char_engine->submit_move(bgf::Move<char>(row, col, sym, from_x, from_y));
        } else {
            accepted = g_session.char_engine->submit_move(bgf::Move<char>(row, col, sym));
        }
    }

    if (!accepted) {
        SetWindowTextA(g_lblStatus, "Invalid move! Check rules/input and try again.");
        return;
    }

    run_ai_turns_if_needed();
    refresh_ui(true);
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            g_hwnd = hwnd;
            g_uiFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
            g_cellFont = CreateFontA(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

            // الصف الأول: اختيار اللعبة وزر البدء
            g_comboGame = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
                20, 15, 250, 260, hwnd, (HMENU)ID_COMBO_GAME, nullptr, nullptr);
            for (int i = 0; i < kGamesCount; ++i) {
                SendMessageA(g_comboGame, CB_ADDSTRING, 0, (LPARAM)kGamesList[i]);
            }
            SendMessageA(g_comboGame, CB_SETCURSEL, 0, 0);

            HWND hStart = CreateWindowA("BUTTON", "Start / Reset", WS_VISIBLE | WS_CHILD,
                280, 14, 115, 28, hwnd, (HMENU)ID_BTN_START, nullptr, nullptr);

            // نوع اللاعب الأول والثاني
            g_comboP1 = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
                405, 15, 110, 120, hwnd, (HMENU)ID_COMBO_P1_TYPE, nullptr, nullptr);
            g_comboP2 = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
                525, 15, 110, 120, hwnd, (HMENU)ID_COMBO_P2_TYPE, nullptr, nullptr);

            const char* pTypes[] = { "Human", "Random", "AI" };
            for (const char* pt : pTypes) {
                SendMessageA(g_comboP1, CB_ADDSTRING, 0, (LPARAM)pt);
                SendMessageA(g_comboP2, CB_ADDSTRING, 0, (LPARAM)pt);
            }
            SendMessageA(g_comboP1, CB_SETCURSEL, 0, 0);
            SendMessageA(g_comboP2, CB_SETCURSEL, 0, 0);

            // الصف الثاني: مدخلات إضافية (رقم/حرف وإحداثيات الحركة السابقة)
            CreateWindowA("STATIC", "Sym/Num:", WS_VISIBLE | WS_CHILD,
                20, 52, 65, 22, hwnd, nullptr, nullptr, nullptr);
            g_editSymbol = CreateWindowA("EDIT", "1", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER,
                88, 50, 50, 24, hwnd, (HMENU)ID_EDIT_SYMBOL, nullptr, nullptr);

            CreateWindowA("STATIC", "From X:", WS_VISIBLE | WS_CHILD,
                150, 52, 50, 22, hwnd, nullptr, nullptr, nullptr);
            g_editFromX = CreateWindowA("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER,
                202, 50, 40, 24, hwnd, (HMENU)ID_EDIT_FROM_X, nullptr, nullptr);

            CreateWindowA("STATIC", "From Y:", WS_VISIBLE | WS_CHILD,
                252, 52, 50, 22, hwnd, nullptr, nullptr, nullptr);
            g_editFromY = CreateWindowA("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER,
                304, 50, 40, 24, hwnd, (HMENU)ID_EDIT_FROM_Y, nullptr, nullptr);

            // الصف الثالث: حالة الدور وتوضيح مختصر
            g_lblStatus = CreateWindowA("STATIC", "Ready", WS_VISIBLE | WS_CHILD,
                20, 84, 620, 24, hwnd, nullptr, nullptr, nullptr);
            g_lblExtra = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD,
                20, 110, 620, 24, hwnd, nullptr, nullptr, nullptr);

            // تطبيق الخط البسيط على عناصر التحكم
            EnumChildWindows(hwnd, [](HWND child, LPARAM fontParam) -> BOOL {
                SendMessageA(child, WM_SETFONT, (WPARAM)fontParam, TRUE);
                return TRUE;
            }, (LPARAM)g_uiFont);
            (void)hStart;

            start_selected_game();
            return 0;
        }

        case WM_COMMAND: {
            int id = LOWORD(wParam);
            if (id == ID_BTN_START) {
                start_selected_game();
                return 0;
            }
            if (id >= ID_CELL_BASE) {
                int idx = id - ID_CELL_BASE;
                int cols = 1;
                if (g_session.is_numeric && g_session.int_board) {
                    cols = g_session.int_board->get_columns();
                } else if (g_session.char_board) {
                    cols = g_session.char_board->get_columns();
                }
                if (cols > 0) {
                    handle_cell_click(idx / cols, idx % cols);
                }
                return 0;
            }
            break;
        }

        case WM_DESTROY: {
            for (HWND btn : g_cellButtons) {
                if (btn) DestroyWindow(btn);
            }
            if (g_cellFont) DeleteObject(g_cellFont);
            if (g_uiFont) DeleteObject(g_uiFont);
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

} // namespace

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "AllBoardGamesGUI";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "AllBoardGamesGUI",
        "CS213 Board Games - Simple GUI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 680, 660,
        nullptr, nullptr, hInstance, nullptr
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}