#include "Classes.h"

SUSXOBoard::SUSXOBoard() : bgf::Board<char>(3, 3, char{}){}

bool SUSXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != char{}){
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    check(move);
    return true;
}


int SUSXOBoard::count_sus() const{
    int temp = 0;

    for(int x=0 ; x<3 ; x++){
        if(board[x][0] == 'S' && board[x][1] == 'U' && board[x][2] == 'S') temp++;
        if(board[0][x] == 'S' && board[1][x] == 'U' && board[2][x] == 'S') temp++;
    }

    if(board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') temp++;
    if(board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') temp++;

    return temp;
}

void SUSXOBoard::check(const bgf::Move<char>& move){
    int temp = count_sus();

    if(temp > last_num){
        if(move.get_symbol() == 'S') count_s += (temp - last_num);
        else                         count_u += (temp - last_num);
        last_num = temp;
    }
}


bool SUSXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x, y) || board[x][y] == char{}) return false;

    int before = count_sus();      // عدد الـ SUS قبل المسح
    board[x][y] = char{};
    int after = count_sus();       // وبعده
    int lost = before - after;     // الـ SUS اللي الحركة دي كانت مكوّنها

    if(move.get_symbol() == 'S') count_s -= lost;
    else                         count_u -= lost;

    last_num = after;
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> SUSXOBoard::clone() const{
    return std::make_unique<SUSXOBoard>(*this);
}


bool SUSXOBoard::is_win(const bgf::Player<char>& player) const{
    if(n_moves != 9){
        return false;
    }

    char s = player.get_symbol();

    if(s == 'S'){
        return count_s > count_u;
    }else{
        return count_u > count_s;
    }
}


bool SUSXOBoard::is_draw(const bgf::Player<char>& player)const {
    if(n_moves != 9) return false;

    return count_s == count_u;
}


bool SUSXOBoard::is_lose(const bgf::Player<char>& player) const{
    if(n_moves != 9){
        return false;
    }

    char s = player.get_symbol();

    if(s == 'U'){
        return count_s > count_u;
    }else{
        return count_u > count_s;
    }
}


std::vector<bgf::Move<char>> SUSXOBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    for(int i=0 ; i<3 ; i++){
        for(int j=0 ; j<3 ; j++){
            if(board[i][j] == char{}){
                moves.push_back(bgf::Move(i, j, symbol));
            }
        }
    }

    return moves;
}


SUSXOConsole::SUSXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSXOConsole::setup_players() {
    auto create = [this](std::string label, char symbol) -> std::shared_ptr<bgf::Player<char>>{
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch(type){
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create("Player S", 'S'),
        create("Player U", 'U')
    };
}


std::optional<bgf::Move<char>> SUSXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>2 || x<0 || y>2 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}


SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char SUSMinimaxPlayer::opponent_symbol() const{
    return (symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::minimax(SUSXOBoard& b, bool maximizing) const{
    // الحالة النهائية: الـ board اتملا
    if(b.get_n_moves() == 9){
        int mine   = (symbol == 'S') ? b.get_score_s() : b.get_score_u();
        int theirs = (symbol == 'S') ? b.get_score_u() : b.get_score_s();
        int diff = mine - theirs;

        int outcome = (diff > 0) ? 100 : (diff < 0 ? -100 : 0);
        return outcome + diff;
    }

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

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move(){
    const bgf::Board<char>* real = get_board_ptr();
    if(!real) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = real->clone();
    SUSXOBoard* b = dynamic_cast<SUSXOBoard*>(sim.get());
    if(!b) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = b->get_valid_moves(symbol);
    if(candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for(const auto& move : candidates){
        b->update_board(move);
        int score = minimax(*b, false);
        b->undo_move(move);

        if(score > best_score){
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}