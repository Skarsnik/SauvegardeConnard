#pragma once
#include "backuptask.h"

#include <QProcess>

class RobocopyTask : public BackupTask
{
    Q_OBJECT
public:
    explicit RobocopyTask(QObject *parent = nullptr, bool dummy = false);
    Q_PROPERTY(std::filesystem::path jobFile READ jobFile FINAL)
    Q_PROPERTY(std::filesystem::path logFile READ logFile FINAL)
    Q_PROPERTY(bool mirrorMode READ mirrorMode WRITE setMirrorMode FINAL)

    // BackupTask interface
public:
    void prepare();
    void run();

    std::filesystem::path jobFile() const;

    std::filesystem::path logFile() const;

    bool mirrorMode() const;
    void setMirrorMode(bool newMirrorMode);

private:
    QProcess* robocopyRunner = nullptr;
    std::filesystem::path m_jobFile;
    std::filesystem::path m_logFile;
    bool m_mirrorMode = false;
    QList<QByteArray>     summaryOutput;
    bool m_dummyMode = false;

    // Used in the process read output
    quint32 longBarCount = 0;
    bool    startTimeGet = false;
    quint32 startTimeLineCount = 0;

    void onReadyReadStandardOutput();
    void onReadyReadStandardError();
    void onStateChanged(QProcess::ProcessState state);
    void onRobocopyFinished(int exitCode);
    void processSummary();
};

