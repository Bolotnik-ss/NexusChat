#ifndef MAINWINDOW_AND_CLIENT_H
#define MAINWINDOW_AND_CLIENT_H

#include <QMainWindow>
#include <QTcpSocket>

class MainWindow;
class Client;

namespace Ui {
class MainWindow;
}

/**
 * @brief Класс MainWindow представляет основное окно чата.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QMainWindow* parent = nullptr, Client* client = nullptr);
    ~MainWindow();

private slots:
    void UpdateButtons();       // Обновление состояния кнопок интерфейса
    void Get_List(QString);     // Получение списка доступных чатов
    void Try_Create();          // Попытка создания нового чата
    void Create(QString);       // Обработка результата создания чата
    void Try_Join();            // Попытка присоединения к чату
    void Join(QString);         // Обработка результата присоединения
    void Try_Select();          // Попытка выбора чата для общения
    void Select(QString);       // Обработка результата выбора
    void Send();                // Отправка сообщения
    void Get(QString);          // Получение нового сообщения
    void Error(QString);        // Отображение ошибок

private:
    Ui::MainWindow *ui;
    Client* client;             // Ссылка на объект сетевого клиента
};

/**
 * @brief Класс Client управляет сетевым взаимодействием на стороне клиента.
 */
class Client : public QObject
{
    Q_OBJECT

public:
    explicit Client(QObject *parent = nullptr);

    /**
     * @brief Установка соединения с сервером.
     */
    void Connect(QString address, quint16 port);

    /**
     * @brief Отправка строкового сообщения на сервер.
     */
    void SendToServer(QString str);

    // Сеттеры и геттеры для состояния клиента
    void Set_Login(QString login);
    QString Get_Login();
    void Set_Active_Chat(QString chat);
    QString Get_Active_Chat();

private:
    QTcpSocket* socket;         // TCP сокет
    QByteArray Data;            // Буфер для формирования пакетов
    quint16 nextBlockSize;      // Ожидаемый размер блока данных
    QString Login;              // Логин текущего пользователя
    QString Active_Chat;        // Имя текущего активного чата

public slots:
    void slotDisconnected();    // Обработка разрыва соединения
    void slotReadyRead();       // Чтение входящих данных

signals:
    void connectionError();     // Сигнал ошибки подключения
    void getMessage(QString);   // Сигнал получения сообщения/команды

};

#endif // MAINWINDOW_AND_CLIENT_H