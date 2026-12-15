#include "Classes.h"

NXOBoard::NXOBoard() : bgf::Board<int>(3, 3, int{}){}

bool NXOBoard::update_board(const bgf::Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();
    int symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != int{} || symbol < 1 || symbol > 9 || exist[symbol]){
        return false;
    }

    exist[symbol] = true;
    n_moves++;
    board[x][y] = symbol;
    return true;
}


bool NXOBoard::is_win(const bgf::Player<int>& player) const{
    for(int i=0 ; i<3 ; i++){
        if((board[i][0] + board[i][1] + board[i][2] == 15 && board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) ||
            board[0][i] + board[1][i] + board[2][i] == 15 && board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0)
            return true;
    }
    
    return (board[0][0] + board[1][1] + board[2][2] == 15 && board[0][0]!=0 && board[1][1]!=0 && board[2][2]!=0||
            board[0][2] + board[1][1] + board[2][0] == 15 && board[0][2]!=0 && board[1][1]!=0 && board[2][0]!=0);
}

bool NXOBoard::is_draw(const bgf::Player<int>& player) const{
    return n_moves == 9 && !(is_win(player));
}


std::vector<bgf::Move<int>> NXOBoard::get_valid_moves(int symbol) const{
    std::vector<bgf::Move<int>> moves;

    for(int i=2 ; i<=9 ; i+=2)
    {
        if(!exist[i])
        {
            for(int j=0 ; j<3 ; j++)
            {
                for(int k=0 ; k<3 ; k++)
                {
                    if(board[j][k] == int{})
                    {
                        moves.push_back(bgf::Move(j, k, i));
                    }
                }
            }
        }
    }

    return moves;
}


NXOConsole::NXOConsole() : bgf::ConsoleUI<int>(3){}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NXOConsole::setup_players(){
    display_message("You now play Numerical X O. you must enter ---ODD--- numbers only\n");
    auto create = [this](std::string label, std::string s) -> std::shared_ptr<bgf::Player<int>>{
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(s);

        switch(type){
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<int>>(name, int{});
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<int>>(name, int{}, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create("Player 1", "1"),
        create("Player 2", "2")
    };
}

std::optional<bgf::Move<int>> NXOConsole::get_human_move(const bgf::Player<int>& player){
    int x, y, symbol;

    std::cout << "Enter your move\n";
    std::cout << "Enter X and y respectively. and make sure they don't exceed 2 and not below 0\n";

    while(!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invaild input. follow the instructions.\n";
    }

    std::cout << "Enter odd number between 0-9 and make sure you didn't use it before.\n";
    while (!(std::cin >> symbol) || !(symbol & 1)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter an odd number: \n";
    }

    return bgf::Move(x, y, symbol);
}