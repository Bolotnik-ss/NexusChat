#ifndef DATABASE_FACADE_H
#define DATABASE_FACADE_H

#include <QHash>
#include <QRegularExpression>
#include <QDateTime>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "user_info.h"
#include "conversation_info_factory.h"

/**
 * @brief Класс Database_Facade реализует паттерн "Фасад" для управления данными.
 * 
 * Данный класс обеспечивает персистентное хранение данных в формате JSON,
 * управляет структурой папок для истории сообщений и предоставляет
 * интерфейс для работы с пользователями и чатами.
 */
class Database_Facade
{
private:
    QHash<QString, User_Info>* Users;              // Хранилище данных пользователей
    QHash<QString, Abstract_Chat_Info*>* Chats;    // Хранилище активных чатов

    /**
     * @brief Сохранение всех данных (пользователи и чаты) на диск в формате JSON.
     */
    void saveToDisk();

    /**
     * @brief Загрузка данных с диска при старте сервера.
     */
    void loadFromDisk();

    /**
     * @brief Создание необходимой структуры папок (data/history).
     */
    void ensureStorageStructure();

public:
    /**
     * @brief Конструктор фасада базы данных.
     * Инициализирует хранилища и загружает данные с диска.
     */
    Database_Facade(QHash<QString, User_Info>* users, QHash<QString, Abstract_Chat_Info*>* chats);

    /**
     * @brief Обработка текстового запроса от клиента.
     */
    QString Request(QString request, QTcpSocket* client_socket, QVector<QTcpSocket*>* Sockets);

    /**
     * @brief Обработка отключения клиента.
     */
    void disconnect(QTcpSocket* client_socket);
};

#endif // DATABASE_FACADE_H
