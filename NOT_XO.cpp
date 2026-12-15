#include "Classes.h"

NotXOBoard::NotXOBoard() : bgf::Board<char>(3, 3, char{}){}


bool NotXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x, y) || board[x][y] == char{}) return false;

    board[x][y] = char{};
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> NotXOBoard::clone() const{
    return std::make_unique<NotXOBoard>(*this);
}


bool NotXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != char{}) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}


bool NotXOBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}


bool NotXOBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s) ;
}


bool NotXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player);
}


std::vector<bgf::Move<char>> NotXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == char{}) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}


NotXOConsole::NotXOConsole() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> NotXOConsole::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<NotXOMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> NotXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    std::cout << "Enter your move x and you respectively.\n";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


NotXOMinimaxPlayer::NotXOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char NotXOMinimaxPlayer::opponent_symbol() const{
    return (symbol == 'X') ? 'O' : 'X';
}

int NotXOMinimaxPlayer::minimax(bgf::Board<char>& b, bool maximizing) const{
    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    int empties = 9 - b.get_n_moves();          // الخانات الفاضية (بتحدد سرعة النتيجة)

    if(b.is_lose(me))  return -(10 + empties);  // أنا كوّنت خط: خسرت
    if(b.is_lose(opp)) return  (10 + empties);  // الخصم كوّن خط: كسبت
    if(empties == 0)   return 0;                // اللوح اتملا: تعادل

    char turn = maximizing ? symbol : opponent_symbol();

    if(maximizing){
        int best = std::numeric_limits<int>::min();
        for(const auto& move : b.get_valid_moves(turn)){
            b.update_board(move);
            best = std::max(best, minimax(b, false));
            b.undo_move(move);
        }
        return best;
    }
    else{
        int best = std::numeric_limits<int>::max();
        for(const auto& move : b.get_valid_moves(turn)){
            b.update_board(move);
            best = std::min(best, minimax(b, true));
            b.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> NotXOMinimaxPlayer::choose_move(){
    const bgf::Board<char>* real = get_board_ptr();
    if(!real) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = real->clone();
    if(!sim) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if(candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for(const auto& move : candidates){
        sim->update_board(move);
        int score = minimax(*sim, false);
        sim->undo_move(move);

        if(score > best_score){
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}