#include <QtTest>

#include "../dummytask.h"
// add necessary includes here

class TestTask : public QObject
{
    Q_OBJECT

public:
    TestTask();
    ~TestTask();

private slots:
    void test_basic_dummy();
};

TestTask::TestTask() {}

TestTask::~TestTask() {}

void TestTask::test_basic_dummy() {
    DummyTask dummy;
    dummy.name = "Dummy";
    dummy.sourceDirectory = "D:/Plop";
    dummy.targetDirectory = "D:/Piko";
    QSignalSpy spyPrepare(&dummy, &BackupTask::preparationDone);
    dummy.prepare();
    QVERIFY2(spyPrepare.wait(200), "No preparation done signal");
    QSignalSpy spyRun(&dummy, &BackupTask::done);
    dummy.run();
    QVERIFY2(spyRun.wait(200), "No running done signal");
    qDebug() << dummy;
}

QTEST_MAIN(TestTask)

#include "tst_testdummytask.moc"
