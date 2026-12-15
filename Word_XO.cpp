#include "Classes.h"


WordXOBoard::WordXOBoard() : bgf::Board<char>(3, 3, char{}){
    std::ifstream file("dic.txt");

    std::string line;
    while(std::getline(file, line)){
        if(!line.empty() && line.back() == '\r') line.pop_back();
        words.insert(line);
    }
}


bool WordXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();

    if(!in_bounds(x, y) || board[x][y] == char{}) return false;

    board[x][y] = char{};
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> WordXOBoard::clone() const{
    return std::make_unique<WordXOBoard>(*this);
}


bool WordXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != char{}){
        return false;
    }

    
    board[x][y] = symbol;
    n_moves++;
    return true;
}


bool WordXOBoard::is_win(const bgf::Player<char>& player) const{
    std::vector<std::string> arr;
    for(int i=0 ; i<3 ; i++){
        std::string temp = ""; temp += board[i][0]; temp += board[i][1]; temp += board[i][2];
        arr.push_back(temp);
        temp.clear();          temp += board[0][i]; temp += board[1][i]; temp += board[2][i];
        arr.push_back(temp);
    }

    std::string temp ="";
    temp += board[0][0]; temp += board[1][1]; temp += board[2][2];
    arr.push_back(temp);
    temp.clear();
    temp += board[0][2]; temp += board[1][1]; temp += board[2][0];
    arr.push_back(temp);


    for(std::string word : arr){
        auto it = words.find(word);
        if(it != words.end()){
            return true;
        }
    }

    return false;
}


bool WordXOBoard::is_draw(const bgf::Player<char>& player)const{
    return n_moves == 9;
}


std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == char{}){
                for(int i=65 ; i<91 ; i++){
                    moves.push_back(bgf::Move<char>(x, y, char(i)));
                }
            }
        }
    }

    return moves;
}


WordXOConsole::WordXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> WordXOConsole::setup_players() {
    auto create = [this](const std::string& label) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, char{});
        case bgf::PlayerType::AI:
            return std::make_shared<WordMinimaxPlayer>(name, char{});
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, char{}, bgf::PlayerType::HUMAN);
        }
    };

    return { create("Player 1"), create("Player 2") };
}


std::optional<bgf::Move<char>> WordXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>2 || x<0 || y>2 || y<0){
        display_message("Wrong input try again\n");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    char symbol;
    
    display_message("Enter char\n");

    while(!(std::cin >> symbol)){
        display_message("Wrong input\n");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if(symbol > 96 && symbol < 123){
        symbol -= 32;
    }

    return bgf::Move(x, y, symbol);
}


WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

int WordMinimaxPlayer::minimax(bgf::Board<char>& b, int remaining, bool maximizing) const{
    if(b.is_win(*this)) return maximizing ? -(1000 + remaining) : (1000 + remaining);
    if(b.is_draw(*this)) return 0;
    if(remaining == 0)   return 0;

    if(maximizing){
        int best = std::numeric_limits<int>::min();
        for(const auto& move : b.get_valid_moves(symbol)){
            b.update_board(move);
            best = std::max(best, minimax(b, remaining - 1, false));
            b.undo_move(move);
        }
        return best;
    }
    else{
        int best = std::numeric_limits<int>::max();
        for(const auto& move : b.get_valid_moves(symbol)){
            b.update_board(move);
            best = std::min(best, minimax(b, remaining - 1, true));
            b.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move(){
    const bgf::Board<char>* real = get_board_ptr();
    if(!real) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = real->clone();
    if(!sim) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim->get_valid_moves(symbol);
    if(candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves;       // كل الحركات المتساوية في أحسن نتيجة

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