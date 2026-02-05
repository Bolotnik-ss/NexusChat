#ifndef WINDOWS_LOGIN_AND_REGISTRATION_H
#define WINDOWS_LOGIN_AND_REGISTRATION_H

#include <QMainWindow>
#include <QIntValidator>
#include "interface.h"
#include "mainwindow_and_client.h"

class Window_Login;
class Window_Registration;

QT_BEGIN_NAMESPACE
namespace Ui {
class Window_Login;
class Window_Registration;
}
QT_END_NAMESPACE

/**
 * @brief Класс Window_Login реализует окно входа в приложение.
 */
class Window_Login : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Конструктор окна логина.
     * @param parent Родительский виджет.
     * @param client Указатель на сетевой клиент.
     */
    Window_Login(QMainWindow* parent = nullptr, Client* client = nullptr);
    ~Window_Login();

private slots:
    void Show_Password();       // Переключение видимости символов пароля
    void Update_Button();       // Управление доступностью кнопки входа
    void Registration_Window(); // Переход к окну регистрации
    void Log_In();              // Отправка запроса на вход
    void Connection_Error();    // Обработка ошибки соединения
    void Answer(QString);       // Обработка ответа сервера (/l/)

private:
    Ui::Window_Login* ui;
    bool Is_Password_Hidden;    ///< Флаг скрытия пароля (звездочки)
    Client* client;             ///< Ссылка на сетевой клиент
    QMainWindow* window_registration; ///< Указатель на связанное окно регистрации

};

/**
 * @brief Класс Window_Registration реализует окно регистрации нового пользователя.
 */
class Window_Registration : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Конструктор окна регистрации.
     * @param parent Родительский виджет.
     * @param client Указатель на сетевой клиент.
     */
    Window_Registration(QMainWindow* parent = nullptr,  Client* client = nullptr);
    ~Window_Registration();

private slots:
    void Show_Password();       // Переключение видимости пароля
    void Update_Button();       // Валидация введенных данных
    void Login_Window();        // Переход обратно к окну входа
    void Sign_Up();             // Отправка запроса на регистрацию
    void Answer(QString);       // Обработка ответа сервера (/r/)
    void Connection_Error();    // Обработка ошибки соединения

private:
    Ui::Window_Registration* ui;
    bool Is_Password_Hidden;            ///< Флаг скрытия основного пароля
    bool Is_Reply_Password_Hidden;      ///< Флаг скрытия подтверждения пароля
    Client* client;                     ///< Ссылка на сетевой клиент
    QMainWindow* window_login;          ///< Указатель на связанное окно входа

};

#endif // WINDOWS_LOGIN_AND_REGISTRATION_H
