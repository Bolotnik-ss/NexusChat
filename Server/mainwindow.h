#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QIntValidator>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include "server.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief Класс MainWindow для управления серверным приложением.
 * 
 * Предоставляет графический интерфейс для настройки порта, запуска/остановки
 * сервера и мониторинга логов подключений в реальном времени.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Конструктор главного окна.
     * @param parent Указатель на родительский виджет.
     * @param server Указатель на объект сервера.
     */
    MainWindow(QWidget *parent = nullptr, Server* server = nullptr);
    
    /**
     * @brief Деструктор.
     */
    ~MainWindow();

private slots:
    /**
     * @brief Обновляет доступность кнопок управления (Запуск/Остановка).
     */
    void Update_Buttons();

    /**
     * @brief Попытка запустить сервер с портом из поля ввода.
     */
    void Try_Deploy();

    /**
     * @brief Визуальная активация состояния "Сервер запущен".
     */
    void Deploy();

    /**
     * @brief Попытка остановить сервер.
     */
    void Try_Retract();

    /**
     * @brief Визуальная активация состояния "Сервер остановлен".
     */
    void Retract();

    /**
     * @brief Добавление новой записи в поле логов интерфейса.
     * @param log Сообщение для вывода.
     */
    void Write_Log(QString log);

private:
    Ui::MainWindow *ui;         ///< Указатель на сгенерированный UI-класс
    bool Is_Key_Hidden;         ///< Служебный флаг (зарезервировано)
    bool State;                 ///< Текущее состояние сервера (запущен/остановлен)
    Server* server;             ///< Указатель на логическую часть сервера

};
#endif // MAINWINDOW_H