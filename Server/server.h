#ifndef SERVER_H
#define SERVER_H

#include <QTcpServer>
#include "database_facade.h"

/**
 * @brief Класс Server расширяет QTcpServer для управления сетевыми соединениями.
 * 
 * Отвечает за прием новых подключений, чтение данных из сокетов и взаимодействие с фасадом базы данных.
 */
class Server : public QTcpServer
{
    Q_OBJECT

public:
    /**
     * @brief Конструктор сервера.
     * @param db Указатель на фасад базы данных для обработки логики.
     */
    Server(Database_Facade* db);

    /**
     * @brief Запуск сервера на указанном порту.
     */
    void Start(quint16 port);

    /**
     * @brief Остановка сервера.
     */
    void Stop();

private:
    QTcpSocket* socket;              // Временный указатель на текущий сокет
    QVector<QTcpSocket*>* Sockets;   // Список всех подключенных клиентов
    QByteArray Data;                 // Буфер для передачи данных
    quint16 nextBlockSize;           // Размер следующего блока данных для чтения
    Database_Facade* Database;       // Логика обработки данных

    /**
     * @brief Отправка строки данных подключенному клиенту.
     */
    void SendToClient(QString str);

public slots:
    /**
     * @brief Обработка входящего соединения.
     */
    void incomingConnection(qintptr socketDescriptor) override;

    /**
     * @brief Слот обработки отключения сокета.
     */
    void slotDisconnected();

    /**
     * @brief Слот чтения данных из сокета.
     */
    void slotReadyRead();

signals:
    void start();       // Сигнал запуска сервера
    void stop();        // Сигнал остановки сервера
    void log(QString);  // Сигнал для логирования событий в UI
};

#endif // SERVER_H