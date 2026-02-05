#include "conversation_info.h"

/**
 * @brief Конструктор создает объект беседы и инициализирует файл истории.
 * 
 * Файл истории именуется по шаблону "{ИмяЧата}_History.txt" и располагается
 * в рабочей директории сервера.
 * 
 * @param Chat Имя чата.
 */
Conversation_Info::Conversation_Info(QString Chat) : Abstract_Chat_Info()
{
    Members = new QVector<QString>();
    // Формируем путь к файлу истории в подпапке data/history/
    History = new QFile(QString("data/history/%1_History.txt").arg(Chat));
}

/**
 * @brief Возвращает указатель на вектор с логинами участников.
 */
QVector<QString>* Conversation_Info::Get_Members()
{
    return Members;
}

/**
 * @brief Возвращает указатель на объект файла истории.
 */
QFile* Conversation_Info::Get_History()
{
    return History;
}