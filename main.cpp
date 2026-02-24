#include <iostream>
#include <string>

#ifdef _WIN32
    #include <conio.h>
    #define GETCH char klawisz = _getch();
    #define KBHIT _kbhit
#else
    #include <unistd.h>
    #include "ustawienia_terminala.h"
    #define GETCH getch
    #define KBHIT kbhit
#endif

#include "Punkt.h"
#include "Waz.h"
#include "Narzedzia.h"

int main(){
    Waz waz;
    Punkt jablko = losuj_jablko(waz.getCialo());
    do{
        Rysuj(waz.getCialo(), jablko);
        std::this_thread::sleep_for(std::chrono::milliseconds(175));
        if(KBHIT()){
            char klawisz = GETCH();
            #ifdef _WIN32
                if(klawisz == 224 || klawisz == 0 || klawisz == -32){
                    switch(GETCH()){
                        case 72: waz.zmienKierunek(Kierunek::gora); break;
                        case 80: waz.zmienKierunek(Kierunek::dol); break;
                        case 77: waz.zmienKierunek(Kierunek::prawo); break;
                        case 75: waz.zmienKierunek(Kierunek::lewo); break;
                    }
                }
            #else
                if(klawisz == 27){
                    GETCH();
                    switch(GETCH()){
                        case 'A': waz.zmienKierunek(Kierunek::gora); break;
                        case 'B': waz.zmienKierunek(Kierunek::dol); break;
                        case 'C': waz.zmienKierunek(Kierunek::prawo); break;
                        case 'D': waz.zmienKierunek(Kierunek::lewo); break;
                    }
                }
            #endif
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