#include <QtTest>
#include <QDir>
#include <QProcessEnvironment>

#include "../robocopytask.h"
// add necessary includes here

class TestRobocopyTask : public QObject
{
    Q_OBJECT

public:
    TestRobocopyTask();
    ~TestRobocopyTask();

private slots:
    void test_basic_robocopy();
    void test_file_exclusion();

private:
    void clean_target()
    {
        QString testDatasDir = QProcessEnvironment::systemEnvironment().value("SC_TEST_DATAS");
        QDir targetDir(testDatasDir + "/Target");
        targetDir.removeRecursively();
    }
};

TestRobocopyTask::TestRobocopyTask() {}

TestRobocopyTask::~TestRobocopyTask() {}

void TestRobocopyTask::test_basic_robocopy() {
    RobocopyTask robo;
    QString testDatasDir = QProcessEnvironment::systemEnvironment().value("SC_TEST_DATAS");
    qDebug() << "Test dir : " << testDatasDir;
    QFileInfo plop(testDatasDir + "/Source/directory_0");
    QFileInfo plop2(testDatasDir + "/Target/directory_0");
    robo.sourceDirectory = plop.filesystemAbsoluteFilePath();
    robo.targetDirectory = plop2.filesystemAbsoluteFilePath();
    QSignalSpy spyPrepare(&robo, &RobocopyTask::preparationDone);
    robo.prepare();
    QVERIFY2(spyPrepare.wait(200), "No preparation done signal sent");
    QVERIFY2(std::filesystem::exists(robo.jobFile()), "The job file was not created");
    //TODO test that the filename follow the right pattern
    QCOMPARE_EQ(robo.jobFile().extension().string(), ".rcj");
    QFile jobFile(robo.jobFile());
    QVERIFY2(jobFile.open(QIODevice::Text | QIODevice::ReadOnly), "Could not open the job file");
    //qDebug() << jobFile.errorString();
    auto line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, QDir::toNativeSeparators(testDatasDir) + "\\Source\\directory_0");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, QDir::toNativeSeparators(testDatasDir) + "\\Target\\directory_0");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/z");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/mt");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/eta");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/e");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/r:4");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/w:3");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/tee");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/fp");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/unicode");
    line = jobFile.readLine().trimmed();
    QCOMPARE_EQ(line, "/unilog:" + robo.logFile().make_preferred().string());
    QSignalSpy spyStart(&robo, &RobocopyTask::started);
    clean_target();
    robo.run();
    QVERIFY2(spyStart.wait(200), "No started signal");
    QSignalSpy spyDone(&robo, &RobocopyTask::done);
    QVERIFY2(spyDone.wait(1000), "No finished signal");
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.total, 1);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.copied, 1);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.failed, 0);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.mismatched, 0);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.extras, 0);
    QCOMPARE_EQ(robo.taskSummary().filesCount.total, 10);
    QCOMPARE_EQ(robo.taskSummary().filesCount.copied, 10);
    QCOMPARE_EQ(robo.taskSummary().filesCount.failed, 0);
    QCOMPARE_EQ(robo.taskSummary().filesCount.mismatched, 0);
    QCOMPARE_EQ(robo.taskSummary().filesCount.extras, 0);


    //qDebug() << robo.taskSummary();
}

void TestRobocopyTask::test_file_exclusion()
{
    RobocopyTask robo;
    QString testDatasDir = QProcessEnvironment::systemEnvironment().value("SC_TEST_DATAS");
    qDebug() << "Test dir : " << testDatasDir;
    QFileInfo plop(testDatasDir + "/Source/directory_0");
    QFileInfo plop2(testDatasDir + "/Target/directory_0");
    robo.sourceDirectory = plop.filesystemAbsoluteFilePath();
    robo.targetDirectory = plop2.filesystemAbsoluteFilePath();
    robo.excludedFiles.append("file_50.txt");
    QSignalSpy spyPrepare(&robo, &RobocopyTask::preparationDone);
    robo.prepare();
    QVERIFY2(spyPrepare.wait(200), "No preparation done signal sent");
    QFile jobFile(robo.jobFile());
    QVERIFY2(jobFile.open(QIODevice::Text | QIODevice::ReadOnly), "Could not open the job file");
    auto line = jobFile.readLine();
    while (line.isEmpty() == false)
    {
        if (line == "/xf\n")
            break;
        line = jobFile.readLine();
    }
    QVERIFY2(line == "/xf\n", "Job file does not have /xf flag");
    line = jobFile.readLine();
    QVERIFY2(line == "\tfile_50.txt\n", "file_50 listed in file exclusion");
    QSignalSpy spyStart(&robo, &RobocopyTask::started);
    clean_target();
    robo.run();
    QVERIFY2(spyStart.wait(200), "No started signal");
    QSignalSpy spyDone(&robo, &RobocopyTask::done);
    QVERIFY2(spyDone.wait(1000), "No finished signal");
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.total, 1);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.copied, 1);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.failed, 0);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.mismatched, 0);
    QCOMPARE_EQ(robo.taskSummary().directoriesCount.extras, 0);
    QCOMPARE_EQ(robo.taskSummary().filesCount.total, 10);
    QCOMPARE_EQ(robo.taskSummary().filesCount.copied, 9);
    QCOMPARE_EQ(robo.taskSummary().filesCount.failed, 0);
    QCOMPARE_EQ(robo.taskSummary().filesCount.mismatched, 0);
    QCOMPARE_EQ(robo.taskSummary().filesCount.extras, 0);
}

QTEST_MAIN(TestRobocopyTask)

#include "tst_testrobocopytask.moc"
