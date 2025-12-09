#pragma once

#include <QDateTime>



/*Total     Copié    IgnoréDiscordance     ÉCHEC    Extras
    Rép :         1         1         0         0         0         0
    ichiers :        10        10         0         0         0         0
     Octets :   10.00 m   10.00 m         0         0         0         0
      Heures:   0:00:00   0:00:00                       0:00:00   0:00:00
    Fin : dimanche 31 août 2025 17:29:18*/

struct TaskCount
{
    quint64 total = 0;
    quint64 copied = 0;
    quint64 ignored = 0;
    quint64 mismatched = 0;
    quint64 failed = 0;
    quint64 extras = 0;
};

struct TaskSummary
{
    bool    success = false;
    TaskCount directoriesCount;
    TaskCount filesCount;
    TaskCount bytesCount; // Not sure if this is needed?
    QDateTime timeStarted;
    QDateTime timeEnd;
    std::chrono::seconds duration;
 };

QDebug operator<<(QDebug debug, const TaskSummary& task);
QDebug operator<<(QDebug debug, const TaskCount& task);

