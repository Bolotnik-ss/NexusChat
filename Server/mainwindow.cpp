#include "mainwindow.h"
#include "ui_mainwindow.h"

/**
 * @brief Конструктор главного окна сервера.
 * 
 * Настраивает интерфейс, валидаторы для ввода порта, а также выполняет
 * автоматическое определение внешнего IP-адреса через сторонний сервис ipinfo.io.
 * 
 * @param parent Родительский виджет.
 * @param server Указатель на объект сервера для управления его состоянием.
 */
MainWindow::MainWindow(QWidget* parent, Server* server)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , Is_Key_Hidden(true)
    , State(false)
    , server(server)
{
    ui->setupUi(this);

    // Начальное состояние кнопок управления
    ui->Deploy->setEnabled(false);
    ui->Retract->setEnabled(false);

    // Ограничение ввода порта (только числа в диапазоне 0-65535)
    QIntValidator* iv = new QIntValidator(0, 65535);
    ui->Port->setValidator(iv);

    // --- ОПРЕДЕЛЕНИЕ ВНЕШНЕГО IP ---
    QNetworkAccessManager manager;
    QNetworkRequest request(QUrl("http://ipinfo.io/ip"));
    QEventLoop loop;
    
    // Синхронное ожидание ответа от сервиса ipinfo
    QObject::connect(&manager, &QNetworkAccessManager::finished, &loop, &QEventLoop::quit);
    QNetworkReply *reply = manager.get(request);
    loop.exec();

    if (reply->error() == QNetworkReply::NoError)
    {
        QString ipAddress = reply->readAll();
        delete reply;
        // Очистка строки от лишних пробелов/переносов
        QRegularExpression regex("\\s");
        ipAddress.remove(regex);
        ui->IP_Address->setText(ipAddress);
    }
    else
    {
        ui->IP_Address->setText("Ошибка определения!");
        delete reply;
    }

    // Фокус на поле ввода порта для удобства
    ui->Port->setFocus();
    QWidget::setTabOrder(ui->Port, ui->Deploy);

    // --- СОЕДИНЕНИЕ СЛОТОВ И СИГНАЛОВ ---
    
    // Обновление состояния кнопок при вводе текста
    connect(ui->Port, &QLineEdit::textEdited, this, &MainWindow::Update_Buttons);

    // Запуск сервера
    connect(ui->Deploy, &QPushButton::clicked, this, &MainWindow::Try_Deploy);
    connect(ui->Deploy, &QPushButton::clicked, this, &MainWindow::Update_Buttons);

    // Остановка сервера
    connect(ui->Retract, &QPushButton::clicked, this, &MainWindow::Try_Retract);
    connect(ui->Retract, &QPushButton::clicked, this, &MainWindow::Update_Buttons);

    // Обработка сигналов от сетевого ядра сервера
    connect(server, &Server::start, this, &MainWindow::Deploy);
    connect(server, &Server::stop, this, &MainWindow::Retract);
    connect(server, &Server::log, this, &MainWindow::Write_Log);
}

/**
 * Освобождение ресурсов.
 */
MainWindow::~MainWindow()
{
    delete ui;
}

/**
 * @brief Логика активации/деактивации кнопок в зависимости от состояния сервера.
 */
void MainWindow::Update_Buttons()
{
    if(State) // Если сервер запущен
    {
        ui->Deploy->setEnabled(false);
        ui->Retract->setEnabled(true);
    }
    else // Если сервер остановлен
    {
        ui->Retract->setEnabled(false);
        if(!ui->Port->text().isEmpty())
            ui->Deploy->setEnabled(true);
    }
}

/**
 * @brief Передача команды на запуск сервера с указанным портом.
 */
void MainWindow::Try_Deploy()
{
    server->Start((quint16)ui->Port->text().toInt());
}

/**
 * @brief Визуальное подтверждение запуска сервера.
 */
void MainWindow::Deploy()
{
    State = true;
    ui->State->setText("Включен");
    ui->Port->setReadOnly(true);
}

/**
 * @brief Передача команды на остановку сервера.
 */
void MainWindow::Try_Retract()
{
    server->Stop();
}

/**
 * @brief Визуальное подтверждение остановки сервера.
 */
void MainWindow::Retract()
{
    State = false;
    ui->State->setText("Выключен");
    ui->Port->setReadOnly(false);
}

/**
 * @brief Вывод системных сообщений сервера в текстовое поле логов.
 * @param Log Текст сообщения.
 */
void MainWindow::Write_Log(QString Log)
{
    ui->Logs->append(Log);
}