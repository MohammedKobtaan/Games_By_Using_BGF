#include "Classes.h"

_4XOBoard::_4XOBoard() : bgf::Board<char>(4, 4, ' '){
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}


bool _4XOBoard::undo_move(const bgf::Move<char>& move){
    if(!move.has_origin()) return false;

    int x = move.get_x();
    int y = move.get_y();
    int oldx = *move.get_from_x();
    int oldy = *move.get_from_y();
    char s = move.get_symbol();

    if(!in_bounds(x, y) || !in_bounds(oldx, oldy)) return false;
    if(board[x][y] != s || board[oldx][oldy] != ' ') return false;

    board[oldx][oldy] = s;     // القطعة ترجع لمكانها الأصلي
    board[x][y] = ' ';         // والخانة اللي راحت لها تتفضى
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> _4XOBoard::clone() const{
    return std::make_unique<_4XOBoard>(*this);
}


bool _4XOBoard::update_board(const bgf::Move<char>& move) {
    int x=move.get_x();
    int y=move.get_y();
    std::optional<int> x1 = move.get_from_x();
    std::optional<int> y1 = move.get_from_y();
    char s = move.get_symbol();
    int oldx = x1.value_or(0);
    int oldy = y1.value_or(0);

    if(!in_bounds(x, y) || board[x][y] != ' ' || x1==std::nullopt || y1==std::nullopt || board[oldx][oldy]!=s){
        return false;
    }

    if(oldy != y && oldx != x) return false;

    if(x > oldx){
        for(int i=oldx+1 ; i<x ; i++){
            if(board[i][y] != ' ') return false;
        }
    } else if (x < oldx) {
        for(int i=x ; i<oldx ; i++){
            if(board[i][y] != ' ') return false;
        }
    } else if (y > oldy) {
        for(int i=oldy+1 ; i<y ; i++){
            if(board[x][i] != ' ') return false;
        }
    } else if (y < oldy) {
        for(int i=y ; i<oldy ; i++){
            if(board[x][i] != ' ') return false;
        }
    }

    board[oldx][oldy] = ' ';
    board[x][y] = s;
    n_moves++;
    return true;
}


bool _4XOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for(int x=0 ; x<4 ; x++){
        for(int y=0 ; y<2 ; y++){
            if(board[x][y] == s && board[x][y+1] == s && board[x][y+2] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<2 ; x++){
        for(int y=0 ; y<4 ; y++){
            if(board[x][y] == s && board[x+1][y] == s && board[x+2][y] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<2 ; x++){
        for(int y=0 ; y<2 ; y++){
            if(board[x][y] == s && board[x+1][y+1] == s && board[x+2][y+2] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<2 ; x++){
        for(int y=2 ; y<4 ; y++){
            if(board[x][y] == s && board[x+1][y-1] == s && board[x+2][y-2] == s){
                return true;
            }
        }
    }

    return false;
}


bool _4XOBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}


std::vector<bgf::Move<char>> _4XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<4 ; x++){
        for(int y=0 ; y<4 ; y++){
            if(board[x][y] == symbol){
                int px = x, py = y;
                for(px = x-1 ; px >= 0 ; px--){
                    if(!in_bounds(px, y)) break;

                    if(board[px][y] != ' ') break;

                    moves.push_back(bgf::Move<char>(px, y, symbol, x, y));
                }

                px = x;py = y;
                for(px=x+1 ; px<4 ; px++){
                    if(!in_bounds(px, y)) break;

                    if(board[px][y] != ' ') break;

                    moves.push_back(bgf::Move<char>(px, y, symbol, x, y));
                }

                px = x; py =y;
                for(py=y-1 ; py>=0 ; py--){
                    if(!in_bounds(x, py)) break;

                    if(board[x][py] != ' ') break;

                    moves.push_back(bgf::Move<char>(x, py, symbol, x, y));
                }

                px=x; py=y;
                for(py=y+1 ; py<4 ; py++){
                    if(!in_bounds(x, py)) break;

                    if(board[x][py] != ' ') break;

                    moves.push_back(bgf::Move<char>(x, py, symbol, x, y));
                }
            }
        }
    }

    return moves;
}


_4XOConsole::_4XOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> _4XOConsole::setup_players(){
    auto create = [this](std::string label, char symbol) -> std::shared_ptr<bgf::Player<char>>{
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch(type){
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<_4XOMinimaxPlayer>(name, symbol);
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


std::optional<bgf::Move<char>> _4XOConsole::get_human_move(const bgf::Player<char>& player){
    int x, y;
    int oldx, oldy;
    
    display_message("Enter the new position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>3 || x<0 || y>3 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    display_message("Enter old x and y respectively\n");

    while(!(std::cin >> oldx >> oldy) || oldx>3 || oldx<0 || oldy>3 || oldy<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol(), oldx, oldy);
}


_4XOMinimaxPlayer::_4XOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char _4XOMinimaxPlayer::opponent_symbol() const{
    return (symbol == 'X') ? 'O' : 'X';
}

// تقييم الوضع لما العمق يخلص: بنبص على كل خط من 3 خانات
// لو عندي قطعتين والتالتة فاضية: +5، ولو الخصم عنده قطعتين والتالتة فاضية: -5
int _4XOMinimaxPlayer::evaluate(const bgf::Board<char>& b) const{
    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    int score = 0;

    for(int x = 0 ; x < b.get_rows() ; x++){
        for(int y = 0 ; y < b.get_columns() ; y++){
            for(int d = 0 ; d < 4 ; d++){
                int ex = x + 2 * dirs[d][0];
                int ey = y + 2 * dirs[d][1];
                if(!b.in_bounds(ex, ey)) continue;

                int mine = 0, theirs = 0;
                for(int k = 0 ; k < 3 ; k++){
                    char c = b.get_cell(x + k * dirs[d][0], y + k * dirs[d][1]);
                    if(c == symbol)                 mine++;
                    else if(c == opponent_symbol()) theirs++;
                }

                if(mine == 2 && theirs == 0)  score += 5;
                if(theirs == 2 && mine == 0)  score -= 5;
            }
        }
    }

    return score;
}

int _4XOMinimaxPlayer::minimax(bgf::Board<char>& b, int remaining, bool maximizing) const{
    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if(b.is_win(me))   return 1000 + remaining;     // فوز (الأسرع أحسن)
    if(b.is_win(opp))  return -1000 - remaining;    // خسارة (الأبطأ أحسن)
    if(remaining == 0) return evaluate(b);          // خلص العمق

    char turn = maximizing ? symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(turn);
    if(moves.empty()) return evaluate(b);           // اللاعب ده مفيش عنده حركة

    if(maximizing){
        int best = std::numeric_limits<int>::min();
        for(const auto& move : moves){
            b.update_board(move);
            best = std::max(best, minimax(b, remaining - 1, false));
            b.undo_move(move);
        }
        return best;
    }
    else{
        int best = std::numeric_limits<int>::max();
        for(const auto& move : moves){
            b.update_board(move);
            best = std::min(best, minimax(b, remaining - 1, true));
            b.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> _4XOMinimaxPlayer::choose_move(){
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