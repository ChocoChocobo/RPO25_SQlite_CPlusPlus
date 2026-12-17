#include <iostream>
#include "sqlite/sqlite3.h" // Подключаемая библиотека sqlite

// Функция по чтению данных READ
void ShowStudents(sqlite3* db)
{
    // Вспомогательная переменная для хранения указателя на запрос
    // ПО ЭЛЕМЕНТАРНОМУ: в переменную кладем весь результат работы с базой данных, чтобы потом его применить в конце
    sqlite3_stmt* stmt = nullptr;
    // ПО ЭЛЕМЕНТАРНОМУ: в переменную заносим количество строк из таблиц
    int result = sqlite3_prepare_v2 // Подготовка SQL-команды для исполнения
    (
        db,
        "SELECT id, name, age FROM students ORDER BY id;",
        -1,
        &stmt,
        nullptr
    );
    if (result != SQLITE_OK)
    {
        std::cout << "Возникла ошибка во время выполнения SQL-команды!" << std::endl;
        return;
    }
    // С помощью цикла перебираем всех студентов и выводим на консоль
    // sqlite3_step возвращает строку базы данных пока они доступны
    // Пока результат индексов соответствует наличию такой строки
    while ((result = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        // в переменную помещаем конкретную колонку с типом данных, в нашем случае это id, то есть первая колонка
        int id = sqlite3_column_int(stmt, 0);
        // в переменную помещаем имя
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        // в переменную помещаем возраст
        int age = sqlite3_column_int(stmt, 2);
        std::cout << "Id: " << id << ". Имя: " << name << ". Возраст: " << age << std::endl;
    }
    
    // Функция применения обновления к базе данных
    sqlite3_finalize(stmt);
}

// Функция по передаче пользовательских данных UPDATE
void AddStudent(sqlite3* db, std::string name, int age)
{
    sqlite3_stmt* stmt = nullptr;
    // ПО ЭЛЕМЕНТАРНОМУ: в переменную заносим количество строк из таблиц
    int result = sqlite3_prepare_v2 // Подготовка SQL-команды для исполнения
    (
        db,
        "INSERT INTO students(name, age) VALUES (?, ?);",
        -1,
        &stmt,
        nullptr
    );
    // Если возникла ошибка, то аварийно выходим из функции
    if (result != SQLITE_OK)
    {
        std::cout << "Возникла ошибка во время выполнения SQL-команды!" << std::endl;
        return;
    }
    // Иначе строку запроса INSERT INTO изменяем, подвязывая переменные, которые передаются в функцию.
    else
    {
        //         1 - порядковый номер столбца
        //         c_str() - преобразует тип данных string в указатель на символы
        result = sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
        result = sqlite3_bind_int(stmt, 2, age);
    }

    sqlite3_finalize(stmt);
}

// Задание на понимание кода: каков жизненный цикл указателя stmt в функциях AddStudent и ShowStudent. Как происходит очистка памяти у данного указателя?

// Функция для исполнения SQL команд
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

    const char* sql = 
        "CREATE TABLE if not exists students ("
        "id INTEGER PRIMARY KEY,"
        "name TEXT NOT NULL,"
        "age INTEGER NOT NULL CHECK(age >= 0));";
    TryExecuteSQL(db, sql);

    // CRUD
    // Create
    /*TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Vas', 40)");
    TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Ramil', 27)");
    TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Maxim', 57)");
    TryExecuteSQL(db, "INSERT INTO students(name, age) VALUES('Amogus', 165)");*/

    ShowStudents(db);

    sqlite3_close(db);
}

// Практика
// 1. Программно создать новую таблицу с оценками под названием grades со столбцами id, subject, grade, подобрав нужный тип данных.
// 2. Программно заполнить новую таблицу 5 дисциплинами.
// 3. На основе функции ShowStudents написать новую функцию, которая бы выводила данные по таблице успеваемости