#include "server.h"
#include <QTcpSocket>
#include <QDataStream>

/**
 * Инициализация сервера и создание контейнера для сокетов.
 */
Server::Server(Database_Facade* db)
{
    Database = db;
    Sockets = new QVector<QTcpSocket*>();
    nextBlockSize = 0;
}

/**
 * Запуск прослушивания порта.
 */
void Server::Start(quint16 port)
{
    if(this->listen(QHostAddress::Any, port))
    {
        emit log(QString("Сервер запущен на порту: %1").arg(port));
        emit start();
    }
    else
    {
        emit log("Ошибка: не удалось запустить сервер.");
    }
}

/**
 * Остановка сервера и закрытие всех соединений.
 */
void Server::Stop()
{
    if(this->isListening())
    {
        this->close();
        for(QTcpSocket* socketPtr : *Sockets)
        {
            socketPtr->disconnectFromHost();
        }
        emit log("Сервер остановлен.");
        emit stop();
    }
}

/**
 * Обработка нового входящего соединения.
 */
void Server::incomingConnection(qintptr socketDescriptor)
{
    socket = new QTcpSocket;
    socket->setSocketDescriptor(socketDescriptor);

    // Подключаем сигналы для чтения и обработки разрыва связи
    connect(socket, &QTcpSocket::readyRead, this, &Server::slotReadyRead);
    connect(socket, &QTcpSocket::disconnected, this, &Server::slotDisconnected);

    Sockets->push_back(socket);
    emit log(QString("Новое подключение. Дескриптор: %1").arg(socketDescriptor));
}

/**
 * Чтение данных из сокета. Используется QDataStream для корректной сборки пакетов.
 */
void Server::slotReadyRead()
{
    socket = (QTcpSocket*)sender();
    QDataStream in(socket);
    in.setVersion(QDataStream::Qt_6_2);

    if(in.status() == QDataStream::Ok)
    {
        for(;;)
        {
            // Сначала читаем размер блока данных
            if(nextBlockSize == 0)
            {
                if(socket->bytesAvailable() < 2) break;
                in >> nextBlockSize;
            }

            // Ждем, пока весь блок данных придет в сокет
            if(socket->bytesAvailable() < nextBlockSize) break;

            QString str;
            in >> str;
            nextBlockSize = 0;

            emit log("Запрос от клиента: " + str);

            // Обрабатываем запрос через фасад БД
            QString response = Database->Request(str, socket, Sockets);
            
            // Если есть ответ для отправителя, отправляем его
            if(!response.isEmpty())
            {
                SendToClient(response);
            }
        }
    }
    else
    {
        emit log("Ошибка потока данных.");
    }
}

/**
 * Отправка данных текущему сокету.
 */
void Server::SendToClient(QString str)
{
    Data.clear();
    QDataStream out(&Data, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_2);
    
    // Резервируем место под размер блока и пишем строку
    out << quint16(0) << str;
    out.device()->seek(0);
    // Перезаписываем реальный размер данных
    out << quint16(Data.size() - sizeof(quint16));
    
    socket->write(Data);
}

/**
 * Удаление сокета из списка при отключении клиента.
 */
void Server::slotDisconnected()
{
    socket = (QTcpSocket*)sender();
    emit log("Клиент отключился.");
    
    Database->disconnect(socket);
    Sockets->removeOne(socket);
    socket->deleteLater();
}