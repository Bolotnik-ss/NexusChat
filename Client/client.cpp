#include "mainwindow_and_client.h"

/**
 * Конструктор клиента: инициализация сокета и сигналов.
 */
Client::Client(QObject *parent) : QObject{parent}
{
    socket = new QTcpSocket(this);
    nextBlockSize = 0;

    // Подписка на события сокета
    connect(socket, &QTcpSocket::disconnected, this, &Client::slotDisconnected);
    connect(socket, &QTcpSocket::readyRead, this, &Client::slotReadyRead);
}

/**
 * Установка соединения с сервером по адресу и порту.
 */
void Client::Connect(QString Address, quint16 port)
{
    socket->connectToHost(Address, port);
    // Ожидание соединения 5 секунд
    if (!socket->waitForConnected(5000)) 
    {
        emit connectionError();
    }
}

/**
 * Обработка разрыва соединения.
 */
void Client::slotDisconnected()
{
    emit getMessage(QString("/e/Разорвано соединение с сервером./e/"));
    // Сокет будет удален автоматически при уничтожении объекта Client, 
    // но в некоторых случаях полезно вызвать deleteLater.
}

/**
 * Упаковка строки в пакет и отправка на сервер.
 */
void Client::SendToServer(QString str)
{
    Data.clear();
    QDataStream out(&Data, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_6_2);
    
    // Формат пакета: [Размер данных (2 байта)][Данные (строка)]
    out << quint16(0) << str;
    out.device()->seek(0);
    out << quint16(Data.size() - sizeof(quint16));
    
    socket->write(Data);
}

/**
 * Чтение данных из сокета и сборка сообщений.
 */
void Client::slotReadyRead()
{
    QDataStream in(socket);
    in.setVersion(QDataStream::Qt_6_2);

    if(in.status() == QDataStream::Ok)
    {
        QString strres;
        for(;;)
        {
            // Читаем заголовок с размером
            if(nextBlockSize == 0)
            {
                if(socket->bytesAvailable() < 2) break;
                in >> nextBlockSize;
            }

            // Ждем полной доставки блока данных
            if(socket->bytesAvailable() < nextBlockSize) break;

            QString str;
            in >> str;
            nextBlockSize = 0;
            strres += str;
            break; // Обрабатываем один пакет за раз
        }
        // Передаем полученную строку дальше для обработки логикой UI
        emit getMessage(strres);
    }
    else
    {
        emit getMessage("/e/Ошибка чтения потока данных./e/");
    }
}

// Геттеры и сеттеры

void Client::Set_Login(QString Login_)
{
    Login = Login_;
}

QString Client::Get_Login()
{
    return Login;
}

void Client::Set_Active_Chat(QString Active_Chat_)
{
    Active_Chat = Active_Chat_;
}

QString Client::Get_Active_Chat()
{
    return Active_Chat;
}