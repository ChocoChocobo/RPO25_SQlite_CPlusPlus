#include <iostream>
#include "sqlite/sqlite3.h" // Подключаемая библиотека sqlite

int main()
{
    std::cout << sqlite3_libversion() << std::endl;
}