#ifndef ABSTRACT_CHAT_INFO_H
#define ABSTRACT_CHAT_INFO_H

#include <QVector>
#include <QString>
#include <QFile>

/**
 * @brief Абстрактный базовый класс для хранения информации о чате.
 * 
 * Определяет интерфейс для получения списка участников и доступа к файлу истории.
 * Использование абстрактного класса позволяет в будущем реализовать различные типы чатов
 * (например, личные сообщения и групповые беседы) с разной логикой хранения.
 */
class Abstract_Chat_Info
{    
public:
    /**
     * @brief Виртуальный деструктор для корректного удаления наследников.
     */
    virtual ~Abstract_Chat_Info() = default;

    /**
     * @brief Возвращает список логинов участников чата.
     * @return Указатель на вектор строк.
     */
    virtual QVector<QString>* Get_Members() = 0;

    /**
     * @brief Предоставляет доступ к объекту файла, где хранится история сообщений.
     * @return Указатель на QFile.
     */
    virtual QFile* Get_History() = 0;
};

#endif // ABSTRACT_CHAT_INFO_H