#ifndef ABSTRACT_CHAT_INFO_FACTORY_H
#define ABSTRACT_CHAT_INFO_FACTORY_H

#include "abstract_chat_info.h"

/**
 * @brief Абстрактная фабрика для создания объектов Chat_Info.
 * 
 * Реализует паттерн "Фабричный метод", позволяя изолировать процесс создания
 * объектов чата от основной логики сервера.
 */
class Abstract_Chat_Info_Factory
{
public:
    /**
     * @brief Виртуальный деструктор.
     */
    virtual ~Abstract_Chat_Info_Factory() = default;

    /**
     * @brief Создает и возвращает новый объект информации о чате.
     * @param chatName Имя или идентификатор чата.
     * @return Указатель на созданный объект Abstract_Chat_Info.
     */
    virtual Abstract_Chat_Info* Create_Chat_Info(QString chatName) = 0;
};

#endif // ABSTRACT_CHAT_INFO_FACTORY_H