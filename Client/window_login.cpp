#include "windows_login_and_registration.h"
#include "ui_window_login.h"

/**
 * @brief Инициализация окна входа.
 * 
 * Настраивает валидаторы порта, порядок табуляции между полями ввода
 * и соединяет сигналы UI с соответствующими слотами обработки.
 * 
 * @param parent Указатель на родительское окно.
 * @param client Указатель на сетевой клиент.
 */
Window_Login::Window_Login(QMainWindow* parent, Client* client)
    : QMainWindow(parent)
    , ui(new Ui::Window_Login)
    , Is_Password_Hidden(true)
    , client(client)
    , window_registration(parent)
{
    ui->setupUi(this);

    // Стиль для вывода сообщений об ошибках (красный цвет)
    ui->Error->setStyleSheet("color: rgb(250, 55, 55)");

    // По умолчанию скрываем вводимые символы пароля
    ui->Password->setEchoMode(QLineEdit::Password);

    // Кнопка входа заблокирована до ввода всех данных
    ui->Log_In->setEnabled(false);

    // Ограничение ввода порта (0-65535)
    QIntValidator* iv = new QIntValidator(0, 65535);
    ui->Port->setValidator(iv);

    // Настройка фокуса и порядка переключения по Tab
    ui->Login->setFocus();
    QWidget::setTabOrder(ui->Login, ui->Password);
    QWidget::setTabOrder(ui->Password, ui->IP_Address);
    QWidget::setTabOrder(ui->IP_Address, ui->Port);
    QWidget::setTabOrder(ui->Port, ui->Log_In);

    // Подключение событий интерфейса
    connect(ui->Show_Password, &QCheckBox::stateChanged, this, &Window_Login::Show_Password);
    connect(ui->Login, &QLineEdit::textEdited, this, &Window_Login::Update_Button);
    connect(ui->Password, &QLineEdit::textEdited, this, &Window_Login::Update_Button);
    connect(ui->IP_Address, &QLineEdit::textEdited, this, &Window_Login::Update_Button);
    connect(ui->Port, &QLineEdit::textEdited, this, &Window_Login::Update_Button);

    connect(ui->Registration_Window, &QPushButton::clicked, this, &Window_Login::Registration_Window);
    connect(ui->Log_In, &QPushButton::clicked, this, &Window_Login::Log_In);

    // Обработка сетевых ответов и ошибок
    connect(client, &Client::connectionError, this, &Window_Login::Connection_Error);
    connect(client, &Client::getMessage, this, &Window_Login::Answer);
}

Window_Login::~Window_Login()
{
    delete ui;
}

/**
 * @brief Слот для переключения режима отображения пароля (текст/звездочки).
 */
void Window_Login::Show_Password()
{
    Interface::Show(ui->Password, Is_Password_Hidden);
}

/**
 * @brief Активирует кнопку входа, если все поля заполнены.
 */
void Window_Login::Update_Button()
{
    bool allFilled = !ui->Login->text().isEmpty() && 
                     !ui->Password->text().isEmpty() && 
                     !ui->IP_Address->text().isEmpty() && 
                     !ui->Port->text().isEmpty();
    ui->Log_In->setEnabled(allFilled);
}

/**
 * @brief Переход к окну регистрации. Создает его, если оно еще не создано.
 */
void Window_Login::Registration_Window()
{
    if(!window_registration)
    {
        window_registration = new Window_Registration(this, client);
    }
    this->close();
    window_registration->show();
}

/**
 * @brief Обработка попытки входа. Проверяет корректность IP и инициирует соединение.
 */
void Window_Login::Log_In()
{
    ui->Error->clear();
    
    // Регулярное выражение для проверки формата IPv4
    QRegularExpression ipv4Regex(R"((\b25[0-5]\b|\b2[0-4][0-9]\b|\b1[0-9][0-9]\b|\b[1-9]?[0-9]\b)(\.(\b25[0-5]\b|\b2[0-4][0-9]\b|\b1[0-9][0-9]\b|\b[1-9]?[0-9]\b)){3})");
    QRegularExpressionMatch match = ipv4Regex.match(ui->IP_Address->text());

    if(match.hasMatch() || ui->IP_Address->text().toLower() == "localhost")
    {
        // Попытка подключения к серверу
        client->Connect(ui->IP_Address->text(), (quint16)ui->Port->text().toInt());
        
        // Отправка команды авторизации /l/Login//Password/e/
        client->SendToServer(QString("/l/%1//%2/e/").arg(ui->Login->text(), ui->Password->text()));
    }
    else
    {
        ui->Error->setText("Некорректный формат IP-адреса.");
    }
}

/**
 * @brief Слот обработки тайм-аута или ошибки подключения.
 */
void Window_Login::Connection_Error()
{
    ui->Error->setText("Превышено время ожидания ответа сервера. Проверьте IP и порт.");
}

/**
 * @brief Основной обработчик ответов сервера для окна логина.
 */
void Window_Login::Answer(QString answer)
{
    // Обработка ответа на попытку логина
    if(answer.startsWith("/l/"))
    {
        QRegularExpression regex("/l/(.*)/e/");
        QRegularExpressionMatch match = regex.match(answer);
        answer = match.captured(1);

        if(answer == "success")
        {
            // Успешный вход: сохраняем логин и открываем главное окно
            client->Set_Login(ui->Login->text());
            MainWindow* mainwindow = new MainWindow(nullptr, client);
            this->close();
            mainwindow->show();
        }
        else
        {
            ui->Error->setText(answer);
        }
    }
    // Обработка общих системных ошибок
    else if(answer.startsWith("/e/"))
    {
        QRegularExpression regex("/e/(.*)/e/");
        QRegularExpressionMatch match = regex.match(answer);
        if(match.hasMatch())
        {
            ui->Error->setText(match.captured(1));
        }
    }
}