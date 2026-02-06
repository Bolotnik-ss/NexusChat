#include "mainwindow_and_client.h"
#include "ui_mainwindow.h"

/**
 * @brief Конструктор главного окна клиента.
 * 
 * Настраивает список чатов, инициализирует начальное состояние интерфейса
 * и отправляет запрос на сервер для получения списка чатов текущего пользователя.
 * 
 * @param parent Родительское окно.
 * @param client Указатель на объект сетевого взаимодействия.
 */
MainWindow::MainWindow(QMainWindow* parent, Client* client)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , client(client)
{
    ui->setupUi(this);

    // Настройка списка чатов
    ui->Chatlist->setSelectionMode(QAbstractItemView::SingleSelection);

    // Блокировка элементов до выбора чата или ввода данных
    ui->Create->setEnabled(false);
    ui->Join->setEnabled(false);
    ui->Message->setReadOnly(true);

    // Установка фокуса на поле сообщения
    ui->Message->setFocus();
    QWidget::setTabOrder(ui->Message, ui->Identificator);

    // Отображение приветствия
    ui->Label_Chatlist->setText(QString("Список чатов пользователя \"%1\":").arg(client->Get_Login()));

    // Запрос списка чатов с сервера командой /g/ (get)
    client->SendToServer(QString("/g/%1/e/").arg(client->Get_Login()));

    // --- ПОДКЛЮЧЕНИЕ СИГНАЛОВ И СЛОТОВ ---

    // Активация кнопок при вводе ID чата
    connect(ui->Identificator, &QLineEdit::textEdited, this, &MainWindow::UpdateButtons);

    // Получение и отображение списка чатов
    connect(client, &Client::getMessage, this, &MainWindow::Get_List);

    // Создание чата (/c/)
    connect(ui->Create, &QPushButton::clicked, this, &MainWindow::Try_Create);
    connect(client, &Client::getMessage, this, &MainWindow::Create);

    // Присоединение к чату (/j/)
    connect(ui->Join, &QPushButton::clicked, this, &MainWindow::Try_Join);
    connect(client, &Client::getMessage, this, &MainWindow::Join);

    // Выбор чата из списка и загрузка истории (/s/)
    connect(ui->Chatlist, &QListWidget::itemSelectionChanged, this, &MainWindow::Try_Select);
    connect(client, &Client::getMessage, this, &MainWindow::Select);

    // Отправка сообщений (/m/)
    connect(ui->Message, &QLineEdit::returnPressed, this, &MainWindow::Send);
    connect(client, &Client::getMessage, this, &MainWindow::Get);

    // Отображение сетевых ошибок (/e/)
    connect(client, &Client::getMessage, this, &MainWindow::Error);
}

MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief Управление доступностью кнопок "Создать" и "Присоединиться".
 */
void MainWindow::UpdateButtons()
{
    bool hasId = !ui->Identificator->text().isEmpty();
    ui->Create->setEnabled(hasId);
    ui->Join->setEnabled(hasId);
}

/**
 * @brief Парсинг и отображение списка чатов.
 * @param List Строка от сервера в формате /g/Chat1//Chat2/e/
 */
void MainWindow::Get_List(QString List)
{
    if(List.startsWith("/g/"))
    {
        ui->Chatlist->clear();

        QRegularExpression regex("/g/(.*)/e/");
        QRegularExpressionMatch match = regex.match(List);
        List = match.captured(1);
        
        // Разделение списка чатов по разделителю "//"
        QVector<QString> Chats = List.split("//");

        for(const QString& chatName : Chats)
        {
            if(!chatName.isEmpty())
                ui->Chatlist->addItem(chatName);
        }
    }
}

/**
 * @brief Отправка запроса на создание новой беседы.
 */
void MainWindow::Try_Create()
{
    client->SendToServer(QString("/c/%1//%2/e/").arg(client->Get_Login(), ui->Identificator->text()));
}

/**
 * @brief Обработка ответа сервера о создании чата.
 */
void MainWindow::Create(QString Answer)
{
    if(Answer.startsWith("/c/"))
    {
        QRegularExpression regex("/c/(.*)/e/");
        QRegularExpressionMatch match = regex.match(Answer);
        Answer = match.captured(1);

        if(Answer == "success")
        {
            ui->Error->setText("Беседа успешно создана.");
            ui->Error->setStyleSheet("color: rgb(55, 250, 55)");
            // Обновляем список чатов
            client->SendToServer(QString("/g/%1/e/").arg(client->Get_Login()));
        }
        else
        {
            ui->Error->setText(Answer);
            ui->Error->setStyleSheet("color: rgb(250, 55, 55)");
        }
    }
}

/**
 * @brief Отправка запроса на вступление в существующую беседу.
 */
void MainWindow::Try_Join()
{
    client->SendToServer(QString("/j/%1//%2/e/").arg(client->Get_Login(), ui->Identificator->text()));
}

/**
 * @brief Обработка ответа сервера о вступлении в чат.
 */
void MainWindow::Join(QString Answer)
{
    if(Answer.startsWith("/j/"))
    {
        QRegularExpression regex("/j/(.*)/e/");
        QRegularExpressionMatch match = regex.match(Answer);
        Answer = match.captured(1);

        if(Answer == "success")
        {
            ui->Error->setText("Вы успешно добавлены в беседу.");
            ui->Error->setStyleSheet("color: rgb(55, 250, 55)");
            client->SendToServer(QString("/g/%1/e/").arg(client->Get_Login()));
        }
        else
        {
            ui->Error->setText(Answer);
            ui->Error->setStyleSheet("color: rgb(250, 55, 55)");
        }
    }
}

/**
 * @brief Обработка выбора чата из списка. Очистка окна истории и запрос новых данных.
 */
void MainWindow::Try_Select()
{
    ui->History->clear();
    if(!ui->Chatlist->selectedItems().isEmpty())
    {
        ui->Message->setReadOnly(false);
        client->Set_Active_Chat(ui->Chatlist->currentItem()->text());
        // Запрос истории чата командой /s/ (story)
        client->SendToServer(QString("/s/%1/e/").arg(client->Get_Active_Chat()));
    }
    else
    {
        ui->Message->setReadOnly(true);
    }
}

/**
 * @brief Отображение истории сообщений.
 * @param History Ответ от сервера с накопленными сообщениями.
 */
void MainWindow::Select(QString History)
{
    if(History.startsWith("/s/"))
    {
        // История приходит в виде набора строк, каждая в своем теге /s/.../e/
        QVector<QString> Messages = History.split("\n");

        for(const QString& line : Messages)
        {
            QRegularExpression regex("/s/(.*)/e/");
            QRegularExpressionMatch match = regex.match(line);
            if(match.hasMatch())
            {
                ui->History->append(match.captured(1));
            }
        }

        // Прокрутка текста в конец
        QTextCursor cursor = ui->History->textCursor();
        cursor.movePosition(QTextCursor::End);
        ui->History->setTextCursor(cursor);
    }
}

/**
 * @brief Формирование и отправка текстового сообщения.
 */
void MainWindow::Send()
{
    if(ui->Message->text().isEmpty()) return;

    // Формат сообщения: /m/Логин//Чат//Текст/e/
    client->SendToServer(QString("/m/%1//%2//%3/e/").arg(
        client->Get_Login(), 
        client->Get_Active_Chat(), 
        ui->Message->text()));
    
    ui->Message->clear();
}

/**
 * @brief Обработка входящего сообщения (рассылка от сервера).
 */
void MainWindow::Get(QString Message)
{
    if(Message.startsWith("/m/"))
    {
        QRegularExpression regex("/m/(.*)//(.*)/e/");
        QRegularExpressionMatch match = regex.match(Message);
        QString Chat = match.captured(1);
        QString Content = match.captured(2);

        // Добавляем сообщение в окно, только если оно пришло для текущего активного чата
        if(Chat == client->Get_Active_Chat())
        {
            ui->History->append(Content);
        }
    }
}

/**
 * @brief Обработка и отображение критических ошибок.
 */
void MainWindow::Error(QString Answer)
{
    if(Answer.startsWith("/e/"))
    {
        QRegularExpression regex("/e/(.*)/e/");
        QRegularExpressionMatch match = regex.match(Answer);
        if(match.hasMatch())
        {
            ui->Error->setText(match.captured(1));
            ui->Error->setStyleSheet("color: rgb(250, 55, 55)");
        }
    }
}
