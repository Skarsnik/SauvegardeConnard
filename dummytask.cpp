#include "dummytask.h"
#include <QTimer>

DummyTask::DummyTask(QObject *parent)
    : BackupTask{parent}
{

}

void DummyTask::prepare()
{
    qDebug() << "Preparing to run the task";
    QTimer::singleShot(100, this, [=] {
        emit preparationDone(true);
    });
}

void DummyTask::run()
{
    qDebug() << "Running the task";
    QTimer::singleShot(100, this, [=] {
        emit done();
    });
}
