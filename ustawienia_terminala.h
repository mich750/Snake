#pragma once

#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <thread>
#include <chrono>

int kbhit(void);
char getch(void);
