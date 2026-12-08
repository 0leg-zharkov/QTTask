#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle("сервер");

    udpSocket = new QUdpSocket(this);

    //привязка к порту
    if (!udpSocket->bind(QHostAddress::Any, 12345)) {
        ui->textEdit->append("Ошибка: Не удалось занять порт 12345!");
    } else {
        ui->textEdit->append("Сервер запущен. Ожидание сообщений на порту 12345...");
        ui->textEdit->append("");
    }

    connect(udpSocket, &QUdpSocket::readyRead,
            this, &MainWindow::processPendingDatagrams);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::processPendingDatagrams()
{
    while (udpSocket->hasPendingDatagrams()) {
        QByteArray datagram;
        // выделение памяти под размер сообщения
        datagram.resize(udpSocket->pendingDatagramSize());

        udpSocket->readDatagram(datagram.data(), datagram.size());

        QString message = QString::fromUtf8(datagram);

        QString time = QTime::currentTime().toString("hh:mm:ss");

        ui->textEdit->append(QString("Полученное сообщение [%1]: %2").arg(time, message));
    }
}