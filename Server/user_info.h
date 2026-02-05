#ifndef USER_INFO_H
#define USER_INFO_H

#include <QString>
#include <QTcpSocket>
#include <QVector>

/**
 * @brief Класс User_Info представляет модель данных пользователя на стороне сервера.
 * 
 * Хранит информацию о пароле, текущем сетевом соединении, списке чатов, 
 * в которых состоит пользователь, и его текущем статусе (онлайн/оффлайн).
 */
class User_Info
{
private:
    QString Password;           ///< Пароль пользователя для аутентификации
    QTcpSocket* Socket;         ///< Указатель на текущий сокет соединения
    QVector<QString>* Chats;    ///< Список идентификаторов чатов, к которым принадлежит пользователь
    bool State;                 ///< Текущее состояние подключения (true - онлайн, false - оффлайн)

public:
    /**
     * @brief Конструктор для создания нового профиля пользователя.
     * @param password Пароль пользователя.
     * @param socket Указатель на сокет, через который пользователь подключился.
     */
    User_Info(QString password, QTcpSocket* socket);

    /**
     * @brief Возвращает пароль пользователя.
     */
    QString Get_Password();

    /**
     * @brief Обновляет указатель на сокет при повторном подключении.
     */
    void Set_Socket(QTcpSocket* socket);

    /**
     * @brief Возвращает список чатов пользователя.
     */
    QVector<QString>* Get_Chats();

    /**
     * @brief Возвращает текущий сокет пользователя.
     */
    QTcpSocket* Get_Socket();

    /**
     * @brief Возвращает статус пользователя (онлайн/оффлайн).
     */
    bool Get_State();

    /**
     * @brief Устанавливает статус пользователя.
     */
    void Set_State(bool state);
};

#endif // USER_INFO_H