#include "user_info.h"

/**
 * @brief Инициализирует объект пользователя.
 * 
 * При создании пользователя статус по умолчанию устанавливается в true (онлайн),
 * и инициализируется пустой динамический массив для хранения списка чатов.
 * 
 * @param Password_ Пароль пользователя.
 * @param Socket_ Указатель на сокет соединения.
 */
User_Info::User_Info(QString Password_, QTcpSocket* Socket_)
{
    Password = Password_;
    Socket = Socket_;
    State = true;
    Chats = new QVector<QString>();
}

/**
 * @return Пароль пользователя в виде строки.
 */
QString User_Info::Get_Password()
{
    return Password;
}

/**
 * @brief Присваивает пользователю новый сокет (например, при переподключении).
 * @param Socket_ Новый указатель на QTcpSocket.
 */
void User_Info::Set_Socket(QTcpSocket* Socket_)
{
    Socket = Socket_;
}

/**
 * @return Указатель на вектор строк, содержащий названия/ID чатов.
 */
QVector<QString>* User_Info::Get_Chats()
{
    return Chats;
}

/**
 * @return Текущий активный сокет пользователя.
 */
QTcpSocket* User_Info::Get_Socket()
{
    return Socket;
}

/**
 * @return true, если пользователь в сети, иначе false.
 */
bool User_Info::Get_State()
{
    return State;
}

/**
 * @brief Изменяет статус присутствия пользователя в сети.
 * @param State_ Новое состояние.
 */
void User_Info::Set_State(bool State_)
{
    State = State_;
}