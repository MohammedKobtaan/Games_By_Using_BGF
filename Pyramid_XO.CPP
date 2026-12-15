#include "Classes.h"


PyramidXOBoard::PyramidXOBoard() : bgf::Board<char>(3, 5, ' '){}


bool PyramidXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x, y) || board[x][y] == ' '){
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}


std::unique_ptr<bgf::Board<char>> PyramidXOBoard::clone() const{
    return std::make_unique<PyramidXOBoard>(*this);
}


bool PyramidXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || !valid[x][y] || board[x][y] != ' '){
        return false;
    }

    n_moves++;
    board[x][y] = symbol;
    return true;
}


bool PyramidXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for(int x=1 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == s && board[x][y+1] == s && board[x][y+2] == s){
                return true;
            }
        }
    }

    return (board[2][0] == s && board[1][1] == s && board[0][2] == s) ||
           (board[2][4] == s && board[1][3] == s && board[0][2] == s) || 
           (board[0][2] == s && board[1][2] == s && board[2][2] == s)  ;
}


bool PyramidXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::vector<bgf::Move<char>> PyramidXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<5 ; y++){
            if(valid[x][y] && board[x][y] == ' '){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


PyramidXOConsole::PyramidXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidXOConsole::setup_players(){
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<PyramidXOMinimaxPlayer>(name, symbol);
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


std::optional<bgf::Move<char>> PyramidXOConsole::get_human_move(const bgf::Player<char>& player){
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>2 || x<0 || y>4 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}


void PyramidXOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const{
    PyramidXOBoard po;
    for(int y=0 ; y<5 ; y++){
        std::cout << "    " << y;
    }

    std::cout << '\n';

    for(int x=0 ; x<3 ; x++){
        std::cout << x;
        for(int y=0 ; y<5 ; y++){
            if(po.is_valid(x, y)){
                std::cout << " |  " << matrix[x][y];
                continue;
            }

            std::cout << "     ";
        }

        std::cout << '\n';
    }
}


PyramidXOMinimaxPlayer::PyramidXOMinimaxPlayer(std::string name, char symbol) 
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI){
}


char PyramidXOMinimaxPlayer::opponent_symbol(char symbol){
    return (symbol == 'X') ? 'O' : 'X';
}


int PyramidXOMinimaxPlayer::minimax(bgf::Board<char>& board, bool maximizing){
    bgf::Player<char> me("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> op("someone", opponent_symbol(symbol), bgf::PlayerType::HUMAN);

    int empties = 9 - board.get_n_moves();

    if(board.is_win(me)) return   100+empties ;
    if(board.is_win(op)) return -(100+empties);
    if(empties == 0)     return   0;


    if(maximizing){
        int best = std::numeric_limits<int>::min();
        for(bgf::Move<char>& move : board.get_valid_moves(symbol)){
            board.update_board(move);
            best = std::max(best, minimax(board, false));
            board.undo_move(move);
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for(bgf::Move<char>& move : board.get_valid_moves(opponent_symbol(symbol))){
            board.update_board(move);
            best = std::min(best, minimax(board, true));
            board.undo_move(move);
        }
        return best;
    }
}


std::optional<bgf::Move<char>> PyramidXOMinimaxPlayer::choose_move(){
    const bgf::Board<char>* b = get_board_ptr();
    if(!b) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> board = b->clone();
    if(!board) return std::nullopt;

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(symbol);
    if(moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for(bgf::Move<char>& move : moves){
        board->update_board(move);
        int best = minimax(*board, false);
        board->undo_move(move);

        if(best > best_score){
            best_score = best;
            best_move = move;
        }
    }

    return best_move;
}