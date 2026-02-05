#include <QApplication>
#include "windows_login_and_registration.h"

/**
 * Точка входа в клиентское приложение.
 */
int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    // Инициализация объекта сетевого взаимодействия
    Client client;

    // Сначала показываем окно входа (оно создаст MainWindow при успехе)
    Window_Login w(nullptr, &client);
    w.show();

    return a.exec();
}
