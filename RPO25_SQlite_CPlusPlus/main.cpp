#include <iostream>
#include "sqlite/sqlite3.h" // Подключаемая библиотека sqlite

bool TryExecuteSQL(sqlite3* db, const char* sql)
{
    int result = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
    if (result != SQLITE_OK)
    {
        std::cout << "Возникла ошибка во время выполнения SQL-команды!" << std::endl;
        return false;
    }
    return true;
}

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

    // Тема: Использование указателя для определения строки
    // Указатель позволяет сразу выделить необходимое количество памяти для массива символов. Константа здесь позволяет указателю сохранять место в памяти для каждого символа. Синтаксис:
    // Константный указатель на символы, в отличие от элементарной инициализации с помощью массива, не требует от разработчика заранее предопределенный.
    const char* sql = 
        "CREATE TABLE if not exists students ("
        "id INTEGER PRIMARY KEY,"
        "name TEXT NOT NULL,"
        "age INTEGER NOT NULL CHECK(age >= 0));";
    TryExecuteSQL(db, sql);

    // Тема: CRUD-операции
    // C - create
    // R - read
    // U - update
    // D - delete
    // Данные операции лежат в основе всех архитектур веб-приложений, API и баз данных. Прежде чем проектировать базу данных или какой-либо интерфейс, необходимо продумать что пользователь может создавать, читать, редактировать и удалять. Примеры:
    // - create - ситуация, когда с помощью функции-интерфейса можно создать что-то новое в системе (опубликовать пост)
    // - read - ситуация, требующая получения данных на чтение без изменения их (прочитать сообщение)
    // - update - ситуация, требующая от сервера исправления данных (добавление нового фото)
    // - delete- ситуация, требующая от сервера удаления данных (удаление сообщения)

    // Create
    TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Андрюша', 24)");
    TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Амин', 40)");
    TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Артемий', 7)");
    TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Асхаб', 67)");

    sqlite3_close(db);
}