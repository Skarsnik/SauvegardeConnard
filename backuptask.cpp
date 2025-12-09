#include "backuptask.h"

BackupTask::BackupTask(QObject *parent)
    : QObject{parent}
{}

QDebug operator<<(QDebug debug, const BackupTask& task)
{
    debug << task.name << "\n";
    debug << "Source : " << QFileInfo(task.sourceDirectory) << "\n";
    debug << "Target : " << QFileInfo(task.targetDirectory) << "\n";
    if (task.excludedFiles.isEmpty() == false)
    {
        debug << "Excluded files : " << "\n";
        for (const auto &ef : task.excludedFiles)
        {
            debug << QFileInfo(ef) << "\n";
        }
    }
    if (task.excludedDirectories.isEmpty() == false)
    {
        debug << "Excluded Directories : " << "\n";
        for (const auto &ef : task.excludedDirectories)
        {
            debug << QFileInfo(ef) << "\n";
        }
    }
    debug << "Repeat : " << task.periodic;
    return debug;
}

QDebug operator<<(QDebug debug, const TaskSummary& task)
{
    debug << "--Task Summary--\nRepositories : \n";
    debug << task.directoriesCount;
    debug << "Files : \n";
    debug << task.filesCount;
    debug << "Started at " << task.timeStarted << " Ended at " << task.timeEnd;
    std::chrono::hh_mm_ss ndur = std::chrono::hh_mm_ss(task.duration);
    debug.nospace() << " Duration : " << std::format("{}", ndur);
    return debug;
}

QDebug operator<<(QDebug debug, const TaskCount& task)
{
    debug << "\tTotal      : " << task.total << "\n";
    debug << "\tCopied     : " << task.copied << "\n";
    debug << "\tIgnored    : " << task.ignored << "\n";
    debug << "\tMismatched : " << task.mismatched << "\n";
    debug << "\tFailed     : " << task.failed << "\n";
    debug << "\tExtras     : " << task.extras << "\n";
    return debug;
}

BackupTask::TaskError BackupTask::error() const
{
    return m_error;
}

TaskSummary BackupTask::taskSummary() const
{
    return m_taskSummary;
}
