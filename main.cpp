#include <iostream>
#include <string>
#include <unistd.h>

#include "Punkt.h"
#include "Waz.h"
#include "Narzedzia.h"
#include "ustawienia_terminala.h"

int main(){
    Waz waz;
    Punkt jablko = losuj_jablko(waz.getCialo());
    do{
        Rysuj(waz.getCialo(), jablko);
        std::this_thread::sleep_for(std::chrono::milliseconds(175));
        if(kbhit()){
            char klawisz = getch();
            if(klawisz == 27){
                getch();
                switch(getch()){
                    case 'A': waz.zmienKierunek(Kierunek::gora); break;
                    case 'B': waz.zmienKierunek(Kierunek::dol); break;
                    case 'C': waz.zmienKierunek(Kierunek::prawo); break;
                    case 'D': waz.zmienKierunek(Kierunek::lewo); break;
                }
            }
        }
        waz.ruszSie();
        if(waz.getCialo()[0].x == jablko.x && waz.getCialo()[0].y == jablko.y){
            waz.rosnij();
            jablko = losuj_jablko(waz.getCialo());
        }
    }while(!waz.czyUderzyl(wysokosc, szerokosc));
    std::cout << "Koniec gry. Twój wynik: " << waz.getCialo().size() << std::endl;
    zapisz(waz.getCialo().size());
    return 0;
}