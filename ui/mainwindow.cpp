#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->label->setAlignment(Qt::AlignCenter);
    ui->outputLine->setAlignment(Qt::AlignRight);
    ui->outputLine->setFont(QFont("Times New Roman",24));
    ui->outputLine->setReadOnly(true);
    setupConnections();
    updateDisplay();
}



void MainWindow::setupConnections() {
    connect(ui->button0, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button1, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button2, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button3, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button4, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button5, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button6, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button7, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button8, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button9, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->button00, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->point, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->plus, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->minus, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->multiply, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->devision, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->leftScoba, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->RightScoba, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->sqrt, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->oneDevisionX, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->clear, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->Del, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
    connect(ui->equal, &QPushButton::clicked, this, &MainWindow::onButtonClicked);
}

void MainWindow::onButtonClicked() {
    QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    QString buttonText = button->text();

    if (buttonText == "c") {
        facade.pressButton("C");
    }
    else if (buttonText == "Del") {
        facade.pressButton("Del");
    }
    else if (buttonText == "=") {
        facade.pressButton("=");
    }
    else if (buttonText == "sqrt") {
        facade.pressButton("sqrt");
    }
    else if (buttonText == "1/x") {
        facade.pressButton("1/x");
    }
    else if (buttonText == "(") {
        facade.pressButton("(");
    }
    else if (buttonText == ")") {
        facade.pressButton(")");
    }
    else {
        facade.pressButton(buttonText.toStdString());
    }
    updateDisplay();
}

void MainWindow::updateDisplay() {
    std::string displayText = facade.getDisplay();
    ui->outputLine->setText(QString::fromStdString(displayText));
}

MainWindow::~MainWindow()
{
    delete ui;
}
