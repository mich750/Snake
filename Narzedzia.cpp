#include "Narzedzia.h"

int losuj(int min, int max){
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(min, max);
    return dist(gen);
}

void Rysuj(const std::vector<Punkt>& cialo, Punkt jablko){
    system("clear");

    for(int y = 0; y < wysokosc; y++){
        for(int x =0; x <szerokosc; x++){
            if(y==0 || y == wysokosc-1 || x == 0 || x == szerokosc-1){
                std::cout << "#";
            } else if(x==cialo[0].x && y==cialo[0].y){
                std::cout << "O";
            } else if(x==jablko.x && y==jablko.y){
                std::cout << "*";
            } else {
                bool czy_cialo = false;
                for (int i=1; i<cialo.size(); i++){
                    if(x==cialo[i].x && y==cialo[i].y){
                        std::cout << "o";
                        czy_cialo = true;
                        break;
                    }
                }
                if(!czy_cialo){
                    std::cout << " ";
                }
            }
        }
        std::cout << std::endl;
    }
}

Punkt losuj_jablko(const std::vector<Punkt>& cialo_weza){
    Punkt jablko;
    bool blad;
    do{
        blad = false;
        jablko.x = losuj(1, szerokosc-2);
        jablko.y = losuj(1, wysokosc-2);
        for(int i=0; i<cialo_weza.size(); i++){
            if(jablko.x == cialo_weza[i].x && jablko.y == cialo_weza[i].y){
                blad = true;
                break;
            }
        }
    }while(blad);
    return jablko;
}

void zapisz(int wynik){
    int rekord;
    FILE* plikOdczyt = fopen("Najlepszy_wynik.dat", "rb");
    if(plikOdczyt == nullptr){
        FILE* plikZapis = fopen("Najlepszy_wynik.dat", "wb");
        fwrite(&wynik, sizeof(int), 1, plikZapis);
        fclose(plikZapis);
    } else {
        fread(&rekord, sizeof(int), 1, plikOdczyt);
        fclose(plikOdczyt);
        if(wynik > rekord){
            std::cout << "Nowy najlepszy wynik!" << std::endl;
            FILE* plikZapis = fopen("Najlepszy_wynik.dat", "wb");
            fwrite(&wynik, sizeof(int), 1, plikZapis);
            fclose(plikZapis);
        } else {
            std::cout << "Najlepszy wynik: " << rekord << std::endl;
        }
    }
}