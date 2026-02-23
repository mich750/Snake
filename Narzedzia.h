#pragma once

#include <iostream>
#include <random>
#include <memory>
#include <vector>
#include <cstdio>
#include <cstring>

#include "Punkt.h"

const int wysokosc = 10;
const int szerokosc = 30;

int losuj(int min, int max);
void Rysuj(const std::vector<Punkt>& cialo, Punkt jablko);
Punkt losuj_jablko(const std::vector<Punkt>& cialo_weza);
void zapisz(int wynik);