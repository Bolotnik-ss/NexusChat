#ifndef CONVERSATION_INFO_FACTORY_H
#define CONVERSATION_INFO_FACTORY_H

#include "abstract_chat_info_factory.h"
#include "conversation_info.h"

/**
 * @brief Конкретная фабрика для создания объектов типа Conversation_Info.
 */
class Conversation_Info_Factory : public Abstract_Chat_Info_Factory
{
public:
    /**
     * @brief Создает объект Conversation_Info.
     * @param chatName Имя создаваемого чата.
     * @return Указатель на абстрактный интерфейс чата.
     */
    Abstract_Chat_Info* Create_Chat_Info(QString chatName) final;
};

#endif // CONVERSATION_INFO_FACTORY_H