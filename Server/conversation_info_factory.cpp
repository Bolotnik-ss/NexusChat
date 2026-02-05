#include "conversation_info_factory.h"

/**
 * @brief Реализация фабричного метода для создания объектов групповой беседы.
 * @param chatName Имя чата.
 * @return Новый экземпляр Conversation_Info.
 */
Abstract_Chat_Info* Conversation_Info_Factory::Create_Chat_Info(QString chatName)
{
    return new Conversation_Info(chatName);
}