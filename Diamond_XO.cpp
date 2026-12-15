#include "Classes.h"


DXOBoard::DXOBoard() : bgf::Board<char>(7, 7, ' '){}


bool DXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x, y) || board[x][y] == ' ') return false;

    board[x][y] = ' ';
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> DXOBoard::clone() const{
    return std::make_unique<DXOBoard>(*this);
}


bool DXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || !valid[x][y] || board[x][y] != ' '){
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}


bool DXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    bool has3[4] = {false}; bool _4 = false;
    bool has4[4] = {false};

    for (int d = 0; d < 4; d++) {
        int dx = dirs[d][0];
        int dy = dirs[d][1];

        for (int x = 0; x < 7; x++) {
            for (int y = 0; y < 7; y++) {
                if (board[x][y] != s) continue;

                
                int px = x - dx, py = y - dy;
                if (in_bounds(px, py) && board[px][py] == s) continue;

                
                int len = 0;
                int cx = x, cy = y;
                while (in_bounds(cx, cy) && board[cx][cy] == s) {
                    len++;
                    if((len == 3 && _4) || len == 4){
                        break;
                    }
                    cx+=dx; cy+=dy;
                }

                if(len == 4){
                    has4[d] = true;
                    _4 = true;
                } else if (len == 3){
                    has3[d] = true;
                }
            }
        }
    }

    
    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (a != b && has3[a] && has4[b])
                return true;

    return false;
}


bool DXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves==25 && !is_win(player);
}


std::vector<bgf::Move<char>> DXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<7 ; x++){
        for(int y=0 ; y<7 ; y++){
            if(valid[x][y] && board[x][y] == ' '){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


DXOConsole::DXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> DXOConsole::setup_players() {
    auto create = [this](std::string label, char symbol) -> std::shared_ptr<bgf::Player<char>>{
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch(type){
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DXOMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create("Player X", 'X'),
        create("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> DXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    display_message("Enter x and y respectively\n");

    while(!(std::cin >> x >> y)){
        display_message("WRONG!\n");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


void DXOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    auto p = std::make_shared<DXOBoard>();
    std::cout << ' ';
    for(int i=0 ; i<7 ; i++){
        std::cout<<"   " << i;
    }
    std::cout<<'\n';

    for(int x=0 ; x<7 ; x++){
        std::cout << x;
        for(int y=0 ; y<7 ; y++){

            if(p->is_valid(x, y)){
                std::cout << " | " << matrix[x][y];
                continue;
            }

            std::cout << "    ";
        }
        std::cout << '\n';
    }
}


DXOMinimaxPlayer::DXOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char DXOMinimaxPlayer::opponent_symbol() const{
    return (symbol == 'X') ? 'O' : 'X';
}


int DXOMinimaxPlayer::evaluate(const bgf::Board<char>& b) const{
    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    int score = 0;

    for(int d = 0 ; d < 4 ; d++){
        int dx = dirs[d][0];
        int dy = dirs[d][1];

        for(int x = 0 ; x < b.get_rows() ; x++){
            for(int y = 0 ; y < b.get_columns() ; y++){
                char c = b.get_cell(x, y);
                if(c == ' ') continue;

                // بنعد الخط من أول خانة فيه بس
                int px = x - dx, py = y - dy;
                if(b.in_bounds(px, py) && b.get_cell(px, py) == c) continue;

                int len = 0;
                int cx = x, cy = y;
                while(b.in_bounds(cx, cy) && b.get_cell(cx, cy) == c){
                    len++;
                    cx += dx;
                    cy += dy;
                }

                if(len >= 2){
                    int value = len * len;
                    score += (c == symbol) ? value : -value;
                }
            }
        }
    }

    return score;
}

int DXOMinimaxPlayer::minimax(bgf::Board<char>& b, int remaining, bool maximizing) const{
    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if(b.is_win(me))   return 1000 + remaining;     // فوز (الأسرع أحسن)
    if(b.is_win(opp))  return -1000 - remaining;    // خسارة (الأبطأ أحسن)
    if(b.is_draw(me))  return 0;                    // تعادل
    if(remaining == 0) return evaluate(b);          // خلص العمق

    char turn = maximizing ? symbol : opponent_symbol();

    if(maximizing){
        int best = std::numeric_limits<int>::min();
        for(const auto& move : b.get_valid_moves(turn)){
            b.update_board(move);
            best = std::max(best, minimax(b, remaining - 1, false));
            b.undo_move(move);
        }
        return best;
    }
    else{
        int best = std::numeric_limits<int>::max();
        for(const auto& move : b.get_valid_moves(turn)){
            b.update_board(move);
            best = std::min(best, minimax(b, remaining - 1, true));
            b.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> DXOMinimaxPlayer::choose_move(){
    const bgf::Board<char>* real = get_board_ptr();
    if(!real) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = real->clone();
    if(!sim) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if(candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves;     // كل الحركات المتساوية في أحسن نتيجة

    for(const auto& move : candidates){
        sim->update_board(move);
        int score = minimax(*sim, MAX_DEPTH - 1, false);
        sim->undo_move(move);

        if(score > best_score){
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if(score == best_score){
            best_moves.push_back(move);
        }
    }

    std::uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}