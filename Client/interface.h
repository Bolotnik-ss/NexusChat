#ifndef INTERFACE_H
#define INTERFACE_H

#include <QLineEdit>

/**
 * @brief Вспомогательный класс Interface для управления элементами управления GUI.
 * 
 * Предоставляет статические методы для общих задач интерфейса, таких как 
 * переключение видимости вводимого текста (паролей).
 */
class Interface
{
public:
    /**
     * @brief Конструктор по умолчанию.
     */
    Interface(){};

    /**
     * @brief Переключает режим отображения символов в QLineEdit (скрытый/обычный).
     * 
     * Используется для реализации функционала "Показать пароль".
     * 
     * @param LineEdit Указатель на поле ввода.
     * @param Is_Hidden Ссылка на флаг текущего состояния (обновляется внутри метода).
     */
    static void Show(QLineEdit* LineEdit, bool& Is_Hidden)
    {
        if(Is_Hidden)
        {
            // Переключаем в режим обычного текста
            LineEdit->setEchoMode(QLineEdit::Normal);
            Is_Hidden = false;
        }
        else
        {
            // Переключаем в режим маскировки символов (звездочки)
            LineEdit->setEchoMode(QLineEdit::Password);
            Is_Hidden = true;
        }
    }
};

#endif // INTERFACE_H