#include "Infinite_XO.h"
#include "Numerical_XO.h"
using namespace std;

void play_NXO(){
    auto boardptr = std::make_shared<NXOBoard>();
    auto ui       = std::make_shared<NXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<int>(boardptr, players, ui);
    engine.run();
}

void play_IXO(){
    auto boardptr = std::make_shared<IXOBoard>();
    auto ui       = std::make_shared<IXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}



int main()
{
    while(true){
        cout << "1. for Numerical XO\n"
             << "2. for Ininity XO\n"
             << "3. Exit\n";

        int choice;
        while(!(cin >> choice) || choice > 2 || choice < 1){
            cout << "Invaild input\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice)
        {
            case 1:
                play_NXO();
                break;

            case 2:
                play_IXO();
                break;

            case 3:
                return 0;
            default:
                break;
        }
    }
}