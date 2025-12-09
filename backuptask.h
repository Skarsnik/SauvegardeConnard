#pragma once

#include <filesystem>
#include <QObject>
#include <QFileInfo>

#include "tasksummary.h"
#include "scheduledtime.h"

class BackupTask : public QObject
{
    Q_OBJECT
public:
#include "taskerror.h"
#
    Q_ENUM(TaskError)
public:
    explicit BackupTask(QObject *parent = nullptr);
    virtual void    prepare() = 0;
    virtual void    run() = 0;
    QJsonObject toJson() const;
    static BackupTask fromJson(QJsonObject jObj);
    Q_PROPERTY(TaskError error READ error FINAL)
    Q_PROPERTY(TaskSummary taskSummary READ taskSummary FINAL)
    TaskError error() const;

signals:
    void    preparationDone(bool success);
    void    started();
    void    paused();
    void    interupted();
    void    done();

public:
    QString                         name;
    bool                            periodic;
    ScheduledTime                   scheduledTime;
    QDateTime                       nextDate;
    QList<std::filesystem::path>    excludedFiles;
    QList<std::filesystem::path>    excludedDirectories;
    std::filesystem::path           sourceDirectory;
    std::filesystem::path           targetDirectory;
    QFileInfo                       disk;
    QString                         diskName;

    TaskSummary taskSummary() const;

protected:
    TaskError m_error;
    TaskSummary m_taskSummary;
};

QDebug operator<<(QDebug debug, const BackupTask& task);

