#pragma once
#include "BoardGame_Framework.h"
#include <queue>
#include <fstream>
#include <cctype>
#include <set>
#include <algorithm>

//5*5 XO
class _5XOBoard : public bgf::Board<char>{
    private:
        int count_x = 0;
        int count_o = 0;

    public:
        _5XOBoard();
        int get_score_x() const { return count_x; }
        int get_score_o() const { return count_o; }
        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        void check(const bgf::Move<char>& move);
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        bool is_lose(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class _5XOConsole : public bgf::ConsoleUI<char>{
    public:
        _5XOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override ;
};


class _5XOMinimaxPlayer : public bgf::Player<char> {
    private:
        static constexpr int MAX_DEPTH = 4;     // عدد الحركات اللي بيبص عليها قدام

        char opponent_symbol() const;
        int evaluate(const _5XOBoard& b) const;
        int minimax(_5XOBoard& b, int remaining, bool maximizing) const;

    public:
        _5XOMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};


//Diamond 
class DXOBoard : public bgf::Board<char>{
    private:
        bool valid[7][7] = {{0, 0, 0, 1, 0, 0, 0},
                            {0, 0, 1, 1, 1, 0, 0},
                            {0, 1, 1, 1, 1, 1, 0},
                            {1, 1, 1, 1, 1, 1, 1},
                            {0, 1, 1, 1, 1, 1, 0},
                            {0, 0, 1, 1, 1, 0, 0},
                            {0, 0, 0, 1, 0, 0, 0}};

    public:
        DXOBoard();

        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        bool is_valid(int x, int y){return valid[x][y];}
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class DXOConsole : public bgf::ConsoleUI<char> {
    public:
        DXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};


class DXOMinimaxPlayer : public bgf::Player<char> {
    private:
        static constexpr int MAX_DEPTH = 4;
        std::mt19937 rng{std::random_device{}()};

        char opponent_symbol() const;
        int evaluate(const bgf::Board<char>& b) const;
        int minimax(bgf::Board<char>& b, int remaining, bool maximizing) const;

    public:
        DXOMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};


class FourXOBoard : public bgf::Board<char>{
    public:
        FourXOBoard();

        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};

class FourXOConsole : public bgf::ConsoleUI<char>{
    public:
        FourXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};


class FourMinimaxPlayer : public bgf::Player<char> {
    private:
        static constexpr int MAX_DEPTH = 6;     // عدد الحركات اللي الـ AI بيبص عليها قدام

        char opponent_symbol() const;
        int evaluate(const bgf::Board<char>& b) const;
        int minimax(bgf::Board<char>& b, int depth, bool maximizing) const;

    public:
        FourMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};


class IXOBoard : public bgf::Board<char>{
    private:
        std::queue<bgf::Move<char>> current;

    public:
        IXOBoard();

        bgf::Move<char> get_move();
        int get_curr_size();
        virtual bool update_board(const bgf::Move<char>& move) override ;
        virtual bool is_win(const bgf::Player<char>& player) const override ;
        virtual bool is_draw(const bgf::Player<char>& player) const override ;
        virtual bool undo_move(const bgf::Move<char>& move) override ;
        virtual std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class IXOConsole : public bgf::ConsoleUI<char>{
    public:
        IXOConsole();

        virtual std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        virtual std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};


class NotXOBoard : public bgf::Board<char> {
    public:
        NotXOBoard();

        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class NotXOConsole : public bgf::ConsoleUI<char> {
    public:
        NotXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};


class NotXOMinimaxPlayer : public bgf::Player<char> {
    private:
        char opponent_symbol() const;
        int minimax(bgf::Board<char>& b, bool maximizing) const;

    public:
        NotXOMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};


class NXOBoard : public bgf::Board<int>{
    private:
        bool exist[10] = {false};

    public:
        NXOBoard();
        
        bool update_board(const bgf::Move<int>& move) override ;
        bool is_win(const bgf::Player<int>& player) const override ;
        bool is_draw(const bgf::Player<int>& player) const override ;
        std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};


class NXOConsole : public bgf::ConsoleUI<int>{
    public:
        NXOConsole();

        std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override ;
        std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override ;
        
};


class SUSXOBoard : public bgf::Board<char>{
    private:
        int count_s = 0;
        int count_u = 0;
        int last_num = 0;

    public:

        SUSXOBoard();

        int count_sus() const;                          // بتعد كل SUS على الـ board
        int get_score_s() const { return count_s; }
        int get_score_u() const { return count_u; }
        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        void check(const bgf::Move<char>& move);
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        bool is_lose(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class SUSXOConsole : public bgf::ConsoleUI<char>{
    public:
        SUSXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
};


class SUSMinimaxPlayer : public bgf::Player<char> {
    private:
        char opponent_symbol() const;
        int minimax(SUSXOBoard& b, bool maximizing) const;

    public:
        SUSMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};


class WordXOBoard : public bgf::Board<char>{
    private:
        std::set<std::string> words;

    public:
        WordXOBoard();
        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class WordXOConsole : public bgf::ConsoleUI<char>{
    public:
        WordXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
};


class WordMinimaxPlayer : public bgf::Player<char> {
    private:
        static constexpr int MAX_DEPTH = 2;     // حركتي + رد الخصم
        std::mt19937 rng{std::random_device{}()};

        int minimax(bgf::Board<char>& b, int remaining, bool maximizing) const;

    public:
        WordMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};  


class _4XOBoard : public bgf::Board<char>{
    public:
        _4XOBoard();

        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class _4XOConsole : public bgf::ConsoleUI<char>{
    public:
        _4XOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
};


class _4XOMinimaxPlayer : public bgf::Player<char> {
    private:
        static constexpr int MAX_DEPTH = 6;      // عدد الحركات اللي بيبص عليها قدام
        std::mt19937 rng{std::random_device{}()};

        char opponent_symbol() const;
        int evaluate(const bgf::Board<char>& b) const;
        int minimax(bgf::Board<char>& b, int remaining, bool maximizing) const;

    public:
        _4XOMinimaxPlayer(std::string name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;
};


class PyramidXOBoard : public bgf::Board<char>{
    private:
        bool valid[3][5] = {{0, 0, 1, 0, 0},
                            {0, 1, 1, 1, 0},
                            {1, 1, 1, 1, 1}};

    public:
        PyramidXOBoard();
        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;
        bool is_valid(int x, int y) const {return valid[x][y];}
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class PyramidXOConsole : public bgf::ConsoleUI<char>{
    public:
        PyramidXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};


class PyramidXOMinimaxPlayer : public bgf::Player<char>{
    private:
        int minimax(bgf::Board<char>& board, bool maximizing);
        char opponent_symbol(char symbol);
        
    public:
        PyramidXOMinimaxPlayer(std::string name, char symbol);

        std::optional<bgf::Move<char>> choose_move() override;
};


class ObstaclesXOBoard : public bgf::Board<char>{
    public:
        ObstaclesXOBoard();

        void make_obstacle();
        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class ObstaclesXOConsole : public bgf::ConsoleUI<char>{
    public:
        ObstaclesXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};


class UltimateXOBoard : public bgf::Board<char>{
    private:
        bgf::Move<char> last_move{-1, -1, char{}};
        bool is_there_place(int lx, int ly) const;
        char small_win(int lx, int ly) const;

    public:
        UltimateXOBoard();
        std::optional<bgf::Move<char>> get_last_move(){return last_move;}

        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class UltimateXOConsole : public bgf::ConsoleUI<char>{
    public:
        UltimateXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};


class MemoryXOBoard : public bgf::Board<char>{
    public:
        MemoryXOBoard();

        bool update_board(const bgf::Move<char>& move) override ;
        bool is_win(const bgf::Player<char>& player) const override ;
        bool is_draw(const bgf::Player<char>& player) const override ;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class MemoryXOConsole : public bgf::ConsoleUI<char>{
    public:
        MemoryXOConsole();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
        void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
};