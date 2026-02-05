#ifndef CONVERSATION_INFO_H
#define CONVERSATION_INFO_H

#include "abstract_chat_info.h"

/**
 * @brief Класс Conversation_Info реализует конкретную модель групповой беседы.
 * 
 * Наследуется от Abstract_Chat_Info и реализует хранение участников в памяти
 * и истории сообщений в текстовом файле.
 */
class Conversation_Info : public Abstract_Chat_Info
{
private:
    QVector<QString>* Members;  ///< Список логинов участников данной беседы
    QFile* History;             ///< Объект файла для записи и чтения истории сообщений

public:
    /**
     * @brief Конструктор беседы.
     * @param Chat Имя чата, используемое также для формирования имени файла истории.
     */
    Conversation_Info(QString Chat);

    /**
     * @brief Возвращает участников беседы.
     */
    QVector<QString>* Get_Members() final;

    /**
     * @brief Возвращает файл истории беседы.
     */
    QFile* Get_History() final;
};

#endif // CONVERSATION_INFO_H