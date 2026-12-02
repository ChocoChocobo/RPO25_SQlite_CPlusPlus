#include <iostream>
#include "sqlite/sqlite3.h" // Подключаемая библиотека sqlite

int main()
{
    setlocale(LC_ALL, "Ru");

    // Динамическое создание объекта базы данных и инициализация его нулем.
    sqlite3* db = nullptr;
    // Открываем подключение к базе данных. При первом подключении, если такой БД нет, то создаем ее.
    int result = sqlite3_open("students.db", &db);
    if (result != SQLITE_OK)
    {
        std::cout << "Возникла ошибка! Ты олух..." << std::endl;
        sqlite3_close(db);
    }
    std::cout << "БД открыта!" << std::endl;

    sqlite3_close(db);
}