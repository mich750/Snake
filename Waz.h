#pragma once

#include <iostream>
#include <vector>
#include <memory>

#include "Punkt.h"

enum class Kierunek{
    gora,
    dol,
    lewo,
    prawo,
};

class Waz{
    protected:
        std::vector<Punkt> cialo;
        Kierunek kierunek;
    public:
        Waz();
        void ruszSie();
        void rosnij();
        bool czyUderzyl(int granica_dol, int granica_bok);
        const std::vector<Punkt>& getCialo() const;
        void zmienKierunek(Kierunek);
};