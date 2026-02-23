#include "Waz.h"

Waz::Waz(){
    cialo.push_back({15, 5});
    kierunek = Kierunek::prawo;
}

void Waz::rosnij(){
    cialo.push_back(cialo.back());
}

void Waz::ruszSie(){
    for(int i=cialo.size()-1; i>0; i--){
        cialo[i] = cialo[i-1];
    }
    switch (kierunek)
    {
    case Kierunek::gora:
        cialo[0].y--;
        break;
    case Kierunek::dol:
        cialo[0].y++;
        break;
    case Kierunek::prawo:
        cialo[0].x++;
        break;
    case Kierunek::lewo:
        cialo[0].x--;
        break;
    }
}

bool Waz::czyUderzyl(int granica_dol, int granica_bok){
    if(cialo[0].x == 0 || cialo[0].y == 0 || cialo[0].x == granica_bok -1 || cialo[0].y == granica_dol - 1){
        return true;
    }
    if(cialo.size() < 3){
        return false;
    }
    for(int i = 1; i<cialo.size(); i++){
        if(cialo[i].x == cialo[0].x && cialo[i].y == cialo[0].y){
            return true;
        }
    }
    return false;
}

const std::vector<Punkt>& Waz::getCialo() const{
    return cialo;
}

void Waz::zmienKierunek(Kierunek k){
    if(kierunek == Kierunek::gora && k == Kierunek::dol) return;
    if(kierunek == Kierunek::dol && k == Kierunek::gora) return;
    if(kierunek == Kierunek::prawo && k == Kierunek::lewo) return;
    if(kierunek == Kierunek::lewo && k == Kierunek::prawo) return;
    kierunek = k;
}