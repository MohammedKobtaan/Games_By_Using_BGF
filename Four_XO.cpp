#include "Classes.h"

FourXOBoard::FourXOBoard() : bgf::Board<char>(6, 7, ' '){}


bool FourXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x, y) || board[x][y] == ' ') return false;

    board[x][y] = ' ';
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> FourXOBoard::clone() const{
    return std::make_unique<FourXOBoard>(*this);
}


bool FourXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != ' '){
        return false;
    }
    
    if(x != 5 && board[x+1][y] == ' ') return false;

    n_moves++;
    board[x][y] = symbol;
    return true;
}


bool FourXOBoard::is_win(const bgf::Player<char>& player) const{
    char symbol = player.get_symbol();

    //Horizontale search
    for(int x=0 ; x<6 ; x++){
        for(int y=0 ; y<4 ; y++){
            if(board[x][y] == symbol && board[x][y+1] == symbol && board[x][y+2] == symbol && board[x][y+3] == symbol){
                return true;
            }
        }
    }

    //vertical search
    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<7 ; y++){
            if(board[x][y] == symbol && board[x+1][y] == symbol && board[x+2][y] == symbol && board[x+3][y] == symbol){
                return true;
            }
        }
    }

    //digonal search
    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<4 ; y++){
            if(board[x][y] == symbol && board[x+1][y+1] == symbol && board[x+2][y+2] == symbol && board[x+3][y+3] == symbol){
                return true;
            }
        }
    }

    //reverse diagonal
    for(int x=0 ; x<3 ; x++){
        for(int y=3 ; y<7 ; y++){
            if(board[x][y] == symbol && board[x+1][y-1] == symbol && board[x+2][y-2] == symbol && board[x+3][y-3] == symbol){
                return true;
            }
        }
    }

    return false;
}


bool FourXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::vector<bgf::Move<char>> FourXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int y=0 ; y<7 ; y++){
        for(int x=5 ; x>=0 ; x--){
            if(board[x][y] == ' '){
                moves.push_back(bgf::Move(x, y, symbol));
                break;
            }
        }
    }

    return moves;
}


FourXOConsole::FourXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> FourXOConsole::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FourXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>5 || x<0 || y>6 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}


void FourXOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    for(int y=0 ; y<=6 ; y++){
        std::cout << "   " << y;
    }

    std::cout << '\n';

    for(int x=0 ; x<6 ; x++){
        std::cout << x << "|";

        for(int y=0 ; y<7 ; y++){
            std::cout << ' ' << matrix[x][y] << " |";
        }
        std::cout << "\n -----------------------------\n";
    }

    std::cout << std::endl;
}


FourMinimaxPlayer::FourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char FourMinimaxPlayer::opponent_symbol() const{
    return (symbol == 'X') ? 'O' : 'X';
}

// تقييم الوضع لما العمق يخلص: العمود الأوسط أقوى عمود
int FourMinimaxPlayer::evaluate(const bgf::Board<char>& b) const{
    int score = 0;

    for(int x=0 ; x<b.get_rows() ; x++){
        char c = b.get_cell(x, 3);
        if(c == symbol)                   score += 3;
        else if(c == opponent_symbol())   score -= 3;
    }

    return score;
}

int FourMinimaxPlayer::minimax(bgf::Board<char>& b, int depth, bool maximizing) const{
    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if(b.is_win(me))  return 1000 + depth;      // فوز (الأسرع أحسن)
    if(b.is_win(opp)) return -1000 - depth;     // خسارة (الأبطأ أحسن)
    if(b.is_draw(me)) return 0;                 // تعادل
    if(depth == 0)    return evaluate(b);       // خلص العمق

    char turn = maximizing ? symbol : opponent_symbol();

    if(maximizing){
        int best = std::numeric_limits<int>::min();
        for(const auto& move : b.get_valid_moves(turn)){
            b.update_board(move);
            best = std::max(best, minimax(b, depth - 1, false));
            b.undo_move(move);
        }
        return best;
    }
    else{
        int best = std::numeric_limits<int>::max();
        for(const auto& move : b.get_valid_moves(turn)){
            b.update_board(move);
            best = std::min(best, minimax(b, depth - 1, true));
            b.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FourMinimaxPlayer::choose_move(){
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
        int score = minimax(*sim, MAX_DEPTH - 1, false);
        sim->undo_move(move);

        if(score > best_score){
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}