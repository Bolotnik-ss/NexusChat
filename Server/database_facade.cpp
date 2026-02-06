#include "database_facade.h"

/**
 * Конструктор инициализирует ссылки и восстанавливает состояние сервера с диска.
 */
Database_Facade::Database_Facade(QHash<QString, User_Info>* Users_, QHash<QString, Abstract_Chat_Info*>* Chats_)
{
    Users = Users_;
    Chats = Chats_;
    
    ensureStorageStructure(); // Создаем папки
    loadFromDisk();           // Загружаем данные
}

/**
 * Создает папку data/history, если она не существует.
 */
void Database_Facade::ensureStorageStructure()
{
    QDir dir;
    if (!dir.exists("data/history")) {
        dir.mkpath("data/history");
    }
}

/**
 * Сохраняет пользователей и чаты в JSON файлы.
 */
void Database_Facade::saveToDisk()
{
    // 1. Сохранение пользователей
    QJsonObject usersObj;
    for (auto it = Users->begin(); it != Users->end(); ++it) {
        QJsonObject userJson;
        userJson["password"] = it.value().Get_Password();
        
        QJsonArray userChats;
        for (const QString& chatId : *it.value().Get_Chats()) {
            userChats.append(chatId);
        }
        userJson["chats"] = userChats;
        usersObj[it.key()] = userJson;
    }
    
    QFile usersFile("data/users.json");
    if (usersFile.open(QIODevice::WriteOnly)) {
        usersFile.write(QJsonDocument(usersObj).toJson());
        usersFile.close();
    }

    // 2. Сохранение метаданных чатов
    QJsonObject chatsObj;
    for (auto it = Chats->begin(); it != Chats->end(); ++it) {
        QJsonObject chatJson;
        QJsonArray members;
        for (const QString& member : *it.value()->Get_Members()) {
            members.append(member);
        }
        chatJson["members"] = members;
        chatsObj[it.key()] = chatJson;
    }

    QFile chatsFile("data/chats.json");
    if (chatsFile.open(QIODevice::WriteOnly)) {
        chatsFile.write(QJsonDocument(chatsObj).toJson());
        chatsFile.close();
    }
}

/**
 * Загружает данные из JSON файлов обратно в память.
 */
void Database_Facade::loadFromDisk()
{
    // Загрузка пользователей
    QFile usersFile("data/users.json");
    if (usersFile.open(QIODevice::ReadOnly)) {
        QJsonObject usersObj = QJsonDocument::fromJson(usersFile.readAll()).object();
        for (auto it = usersObj.begin(); it != usersObj.end(); ++it) {
            QString login = it.key();
            QJsonObject userJson = it.value().toObject();
            
            // Создаем пользователя (сокет при загрузке nullptr, состояние offline)
            User_Info user(userJson["password"].toString(), nullptr);
            user.Set_State(false);
            
            QJsonArray userChats = userJson["chats"].toArray();
            for (auto chatVal : userChats) {
                user.Get_Chats()->append(chatVal.toString());
            }
            Users->insert(login, user);
        }
        usersFile.close();
    }

    // Загрузка чатов
    QFile chatsFile("data/chats.json");
    if (chatsFile.open(QIODevice::ReadOnly)) {
        QJsonObject chatsObj = QJsonDocument::fromJson(chatsFile.readAll()).object();
        Conversation_Info_Factory factory;
        for (auto it = chatsObj.begin(); it != chatsObj.end(); ++it) {
            QString chatId = it.key();
            Abstract_Chat_Info* chatInfo = factory.Create_Chat_Info(chatId);
            
            QJsonArray members = it.value().toObject()["members"].toArray();
            for (auto memberVal : members) {
                chatInfo->Get_Members()->append(memberVal.toString());
            }
            Chats->insert(chatId, chatInfo);
        }
        chatsFile.close();
    }
}

/**
 * Обработка запросов с автоматическим сохранением состояния при изменениях.
 */
QString Database_Facade::Request(QString String, QTcpSocket* Socket, QVector<QTcpSocket*>* Sockets)
{
    // --- АВТОРИЗАЦИЯ (/l/) ---
    if(String.startsWith("/l/"))
    {
        QRegularExpression regex("/l/(.*)//(.*)/e/");
        QRegularExpressionMatch match = regex.match(String);
        QString login = match.captured(1);
        QString password = match.captured(2);

        if(Users->contains(login))
        {
            if(Users->find(login)->Get_Password() == password)
            {
                Users->find(login)->Set_Socket(Socket);
                Users->find(login)->Set_State(true);
                return "/l/success/e/";
            }
            else return "/l/Неверный пароль./e/";
        }
        else return "/l/Пользователя с таким логином нет в базе./e/";
    }

    // --- РЕГИСТРАЦИЯ (/r/) ---
    else if(String.startsWith("/r/"))
    {
        QRegularExpression regex("/r/(.*)//(.*)/e/");
        QRegularExpressionMatch match = regex.match(String);
        QString login = match.captured(1);
        QString password = match.captured(2);

        if(!Users->contains(login))
        {
            Users->insert(login, User_Info(password, Socket));
            saveToDisk(); // СОХРАНЯЕМ ИЗМЕНЕНИЯ
            return "/r/success/e/";
        }
        else return "/r/Пользователь с таким логином уже зарегистрирован./e/";
    }

    // --- СПИСОК ЧАТОВ (/g/) ---
    else if(String.startsWith("/g/"))
    {
        QRegularExpression regex("/g/(.*)/e/");
        QRegularExpressionMatch match = regex.match(String);
        QString login = match.captured(1);
        if(!Users->contains(login)) return "/g//e/";
        
        QVector<QString>* ChatsList = Users->find(login)->Get_Chats();
        return "/g/" + ChatsList->join("//") + "/e/";
    }

    // --- СОЗДАНИЕ ЧАТА (/c/) ---
    else if(String.startsWith("/c/"))
    {
        QRegularExpression regex("/c/(.*)//(.*)/e/");
        QRegularExpressionMatch match = regex.match(String);
        QString login = match.captured(1);
        QString chat = match.captured(2);

        if(!Chats->contains(chat))
        {
            Conversation_Info_Factory Factory;
            Abstract_Chat_Info* Chat_Info = Factory.Create_Chat_Info(chat);
            Chats->insert(chat, Chat_Info);
            
            Chats->find(chat).value()->Get_Members()->push_back(login);
            Users->find(login)->Get_Chats()->push_back(chat);

            // История пишется в data/history/ через конструктор Conversation_Info
            QString message = QDateTime::currentDateTime().toString("dd.MM.yyyy|HH:mm:ss: ") + login + " создал(а) чат.";
            QFile* History = Chats->find(chat).value()->Get_History();
            if(History->open(QIODevice::WriteOnly | QIODevice::Append)) {
                History->write(QString("/s/%1/e/\n").arg(message).toUtf8());
                History->close();
            }

            saveToDisk(); // СОХРАНЯЕМ ИЗМЕНЕНИЯ
            return "/c/success/e/";
        }
        else return "/c/Чат уже существует./e/";
    }

    // --- ПРИСОЕДИНЕНИЕ (/j/) ---
    else if(String.startsWith("/j/"))
    {
        QRegularExpression regex("/j/(.*)//(.*)/e/");
        QRegularExpressionMatch match = regex.match(String);
        QString login = match.captured(1);
        QString chat = match.captured(2);

        if(Chats->contains(chat))
        {
            if(!Chats->find(chat).value()->Get_Members()->contains(login))
            {
                Chats->find(chat).value()->Get_Members()->push_back(login);
                Users->find(login)->Get_Chats()->push_back(chat);

                QString message = QDateTime::currentDateTime().toString("dd.MM.yyyy|HH:mm:ss: ") + login + " вош(ел/ла) в чат.";
                QFile* History = Chats->find(chat).value()->Get_History();
                if(History->open(QIODevice::WriteOnly | QIODevice::Append)) {
                    History->write(QString("/s/%1/e/\n").arg(message).toUtf8());
                    History->close();
                }

                saveToDisk(); // СОХРАНЯЕМ ИЗМЕНЕНИЯ
                
                // Рассылка уведомления... (код остается прежним)
                QString notification = QString("/m/%1//%2/e/").arg(chat, message);
                for(const QString& member : *Chats->find(chat).value()->Get_Members()) {
                    if(Users->find(member)->Get_State() && member != login) {
                        QTcpSocket* s = Users->find(member)->Get_Socket();
                        QByteArray packet;
                        QDataStream out(&packet, QIODevice::WriteOnly);
                        out.setVersion(QDataStream::Qt_6_2);
                        out << quint16(0) << notification;
                        out.device()->seek(0);
                        out << quint16(packet.size() - sizeof(quint16));
                        s->write(packet);
                    }
                }
                return "/j/success/e/";
            }
            else return "/j/Вы уже в чате./e/";
        }
        else return "/j/Чат не найден./e/";
    }

    // --- ИСТОРИЯ (/s/) ---
    else if(String.startsWith("/s/"))
    {
        QRegularExpression regex("/s/(.*)/e/");
        QRegularExpressionMatch match = regex.match(String);
        QString chat = match.captured(1);

        if(Chats->contains(chat)) {
            QFile* History = Chats->find(chat).value()->Get_History();
            if (History->open(QIODevice::ReadOnly)) {
                QByteArray Packet;
                QDataStream out(&Packet, QIODevice::WriteOnly);
                out.setVersion(QDataStream::Qt_6_2);
                out << quint16(0) << (QString::fromUtf8(History->readAll()));
                History->close();
                out.device()->seek(0);
                out << quint16(Packet.size() - sizeof(quint16));
                Socket->write(Packet);
            }
        }
        return "";
    }

    // --- СООБЩЕНИЕ (/m/) ---
    else if(String.startsWith("/m/"))
    {
        QRegularExpression regex("/m/(.*)//(.*)//(.*)/e/");
        QRegularExpressionMatch match = regex.match(String);
        QString login = match.captured(1);
        QString chat = match.captured(2);
        QString body = match.captured(3);

        if(Chats->contains(chat)) {
            QString formatted = QDateTime::currentDateTime().toString("dd.MM.yyyy|HH:mm:ss|") + login + ": " + body;
            QFile* History = Chats->find(chat).value()->Get_History();
            if(History->open(QIODevice::WriteOnly | QIODevice::Append)) {
                History->write(QString("/s/%1/e/\n").arg(formatted).toUtf8());
                History->close();
            }

            QString fullMsg = QString("/m/%1//%2/e/").arg(chat, formatted);
            for(const QString& member : *Chats->find(chat).value()->Get_Members()) {
                if(Users->find(member)->Get_State()) {
                    QTcpSocket* s = Users->find(member)->Get_Socket();
                    QByteArray packet;
                    QDataStream out(&packet, QIODevice::WriteOnly);
                    out.setVersion(QDataStream::Qt_6_2);
                    out << quint16(0) << fullMsg;
                    out.device()->seek(0);
                    out << quint16(packet.size() - sizeof(quint16));
                    s->write(packet);
                }
            }
        }
        return "";
    }

    return "";
}

void Database_Facade::disconnect(QTcpSocket* Socket)
{
    for(auto it = Users->begin(); it != Users->end(); ++it) {
        if(it.value().Get_Socket() == Socket) {
            it.value().Set_State(false);
            break;
        }
    }
}
