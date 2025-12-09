#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "robocopytask.h"

#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QTimer::singleShot(0, this, [=] {
        init();
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::init()
{
    RobocopyTask* robo = new RobocopyTask;
    robo->sourceDirectory = "E:/Source";
    robo->targetDirectory = "E:/Target";
    robo->prepare();
    robo->run();
}
