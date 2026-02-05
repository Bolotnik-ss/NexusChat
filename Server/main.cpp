#include "mainwindow.h"
#include <QApplication>
#include "user_info.h"
#include "database_facade.h"

/**
 * Точка входа в серверное приложение.
 * Здесь инициализируются основные хранилища данных и фасад.
 */
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Хранилища пользователей и чатов (в памяти для демонстрации)
    QHash<QString, User_Info>* Users = new QHash<QString, User_Info>();
    QHash<QString, Abstract_Chat_Info*>* Chats = new QHash<QString, Abstract_Chat_Info*>();

    // Инициализация фасада базы данных
    Database_Facade* Database = new Database_Facade(Users, Chats);

    // Создание сервера с привязкой к логике базы данных
    Server server(Database);

    // Запуск графического интерфейса управления сервером
    MainWindow w(nullptr, &server);
    w.show();

    return a.exec();
}