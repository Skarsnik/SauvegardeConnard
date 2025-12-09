#include <QStandardPaths>
#include <QDir>
#include <QTimer>
#include <QStringList>
#include <QRegularExpression>

#include "robocopytask.h"

RobocopyTask::RobocopyTask(QObject *parent, bool dummy)
    : BackupTask{parent}
{
    m_dummyMode = dummy;
    robocopyRunner = new QProcess(this);
    robocopyRunner->setWorkingDirectory("C:/");
    robocopyRunner->setProcessEnvironment(QProcessEnvironment::systemEnvironment());
    //qDebug() << "Path : " << robocopyRunner->processEnvironment().value("PATH");
    //qDebug() << "Working directory" << robocopyRunner->workingDirectory();
    //robocopyRunner->setReadChannel(QProcess::StandardError | QProcess::StandardError);
    connect(robocopyRunner, &QProcess::readyReadStandardOutput, this, &RobocopyTask::onReadyReadStandardOutput);
    connect(robocopyRunner, &QProcess::readyReadStandardError, this, &RobocopyTask::onReadyReadStandardError);
    connect(robocopyRunner, &QProcess::finished, this, &RobocopyTask::onRobocopyFinished);
    connect(robocopyRunner, &QProcess::stateChanged, this, [=] (QProcess::ProcessState state) {
        qDebug() << "State " << state;
    });
    connect(robocopyRunner, &QProcess::stateChanged, this, &RobocopyTask::onStateChanged);
    connect(robocopyRunner, &QProcess::started, this, [=] {
        qDebug() << "Started";
        QTimer::singleShot(0, this, [=] {
            emit started();
        });
    });
    connect(robocopyRunner, &QProcess::errorOccurred, this, [=] (QProcess::ProcessError error) {
        qDebug() << "error : " << robocopyRunner->errorString();
    });
}

/*
 * /s exclude empty directory
 * /e include empty directory
 * /z Copies files in restartable mode
 * /mir	Mirrors a directory tree (equivalent to /e plus /purge).
 * Using this option with the /e option and a destination directory, overwrites the destination directory security settings.
 * /mt:<n>	Creates multi-threaded copies with n threads. n must be an integer between 1 and 128. The default value for n is 8
 * /l	Specifies that files are to be listed only (and not copied, deleted, or time stamped).
 * /eta	Shows the estimated time of arrival (ETA) of the copied files.
 * /unilog:<logfile>	Writes the status output to the log file as unicode text (overwrites the existing log file).
 * /job:
 *
 * /r:<n>	Specifies the number of retries on failed copies. The default value of n is 1,000,000 (one million retries).
 * /w:<n>	Specifies the wait time between retries, in seconds. The default value of n is 30 (wait time 30 seconds).
 */

void RobocopyTask::prepare()
{
    // Job dir is appData?
    QString baseDir = QStandardPaths::standardLocations(QStandardPaths::DocumentsLocation)[0];
    QFileInfo unilogFile(baseDir + "/joblog.txt");
    m_logFile = unilogFile.filesystemAbsoluteFilePath();
    QFile  jobFile(baseDir + "/testjob.rcj");
    m_jobFile = jobFile.filesystemFileName();
    qDebug() << "Creating " << jobFile.fileName();
    if (jobFile.open(QIODevice::WriteOnly | QIODevice::Text) == false)
    {
        m_error = TaskError::ROBOCOPY_CANT_CREATE_JOB_FILE;
        QTimer::singleShot(0, this, [=] {
            emit preparationDone(false);
        });
        return ;
    }
    jobFile.write(QByteArray(sourceDirectory.make_preferred().string()) + "\n");
    jobFile.write(QByteArray(targetDirectory.make_preferred().string()) + "\n");
    if (m_dummyMode)
        jobFile.write("/l\n");
    jobFile.write("/z\n/mt\n/eta\n");
    if (m_mirrorMode)
        jobFile.write("/mir\n");
    else
        jobFile.write("/e\n");
    // Retry and wait time TODO need to be a setting
    jobFile.write("/r:4\n/w:3\n/tee\n/fp\n/unicode\n");
    jobFile.write("/unilog:" + QDir::toNativeSeparators(unilogFile.absoluteFilePath()).toLocal8Bit());
    jobFile.write("\n");
    if (excludedFiles.isEmpty() == false)
    {
        jobFile.write("/xf\n");
        for (const std::filesystem::path file : excludedFiles)
        {
            QString sFile = "\t";
            sFile += QString::fromStdString(file.string());
            sFile += "\n";
            jobFile.write(sFile.toLocal8Bit());
        }
    }
    jobFile.close();
    //qDebug() << "Should be done";
    QTimer::singleShot(0, this, [=] {
        emit preparationDone(true);
    });
}



void RobocopyTask::onStateChanged(QProcess::ProcessState state)
{
    qDebug() << state;
}

void RobocopyTask::run()
{
    QFileInfo fi(m_jobFile);
    robocopyRunner->start("robocopy.exe", QStringList() << "/job:" + QDir::toNativeSeparators(fi.absoluteFilePath()));
    //bool ok = robocopyRunner->waitForStarted();
    //qDebug() << ok << robocopyRunner->errorString() << robocopyRunner->state();
    //ok = robocopyRunner->waitForFinished();
    //qDebug() << "Request robocopy to start" << ok;
}

static QDateTime getDateTimeFromRobocopy(QByteArray lineWithTime)
{
    //qDebug() << "To Match" << lineWithTime;
    static QRegularExpression regex("\\:.([^\\r]+)");
    QString realLine = QString::fromLocal8Bit(lineWithTime);
    auto match = regex.match(realLine);
    //qDebug() << match;
    return QLocale::system().toDateTime(match.captured(1), "dddd d MMMM yyyy hh:mm:ss");
}

void RobocopyTask::onReadyReadStandardOutput()
{
    //qDebug() << "Read on stdout";
    auto line = robocopyRunner->readLine();
    while (line != "")
    {
        //qDebug() << line;
        if (line.contains("-------------------------------------------------------------------------------"))
        {
            longBarCount++;
        }
        if (longBarCount == 2 && startTimeGet == false)
        {
            if (startTimeLineCount == 2)
            {
                qDebug() << "Line : " << line;
                m_taskSummary.timeStarted = getDateTimeFromRobocopy(line);
                startTimeGet = true;
                qDebug() << m_taskSummary.timeStarted;
            }
            startTimeLineCount++;

        }
        if (longBarCount == 4)
        {
            qDebug() << line;
            summaryOutput << line;
        }
        line = robocopyRunner->readLine();
    }
}

void RobocopyTask::onReadyReadStandardError()
{
    qDebug() << "Read on stderr";
}

/*
    * 0	No files were copied. No failure was encountered. No files were mismatched. The files already exist in the destination directory; therefore, the copy operation was skipped.
    1	All files were copied successfully.
    2	There are some additional files in the destination directory that aren't present in the source directory. No files were copied.
    3	Some files were copied. Additional files were present. No failure was encountered.
    5	Some files were copied. Some files were mismatched. No failure was encountered.
    6	Additional files and mismatched files exist. No files were copied and no failures were encountered meaning that the files already exist in the destination directory.
    7	Files were copied, a file mismatch was present, and additional files were present.
    8	Several files didn't copy.
*/


void RobocopyTask::onRobocopyFinished(int exitCode)
{
    processSummary();
    if (exitCode < 0 || exitCode > 8)
        emit interupted();
    emit done();
}


/*
-------------------------------------------------------------------------------

               Total     Copié    IgnoréDiscordance     ÉCHEC    Extras
     Rép :        20        20         1         0         0         0
Fichiers :        49        48         1         0         0         0
  Octets :   52.44 m   49.19 m    3.25 m         0         0         0
   Heures:   0:00:00   0:00:00                       0:00:00   0:00:00
   Débit :           1394079729 Octets/sec.
   Débit :            79769.881 Méga-octets/min.
   Fin : jeudi 14 août 2025 10:20:47
*/

void RobocopyTask::processSummary()
{
    quint8 i = 0;
    QMutableListIterator it(summaryOutput);
    // Robocopy output can vary depending on if we receive end of line
    // with the line or not, that why we purge empty line, make this easier
    // to read
    //qDebug() << summaryOutput;
    while (it.hasNext())
    {
        if (it.next() == "\r\n")
            it.remove();
    }
    //qDebug() << summaryOutput;
    auto fillTaskCount = [=](QString toMatch, TaskCount& toFill) {
        QRegularExpression dirAndFileRegex("\\:\\s+(\\d+)\\s+(\\d+)\\s+(\\d+)\\s+(\\d+)\\s+(\\d+)\\s+(\\d+)");
        QRegularExpressionMatch match = dirAndFileRegex.match(toMatch);
        //qDebug() << match;
        toFill.total = match.captured(1).toUInt();
        toFill.copied = match.captured(2).toUInt();
        toFill.ignored = match.captured(3).toUInt();
        toFill.mismatched = match.captured(4).toUInt();
        toFill.failed = match.captured(5).toUInt();
        toFill.extras = match.captured(6).toUInt();
    };
    fillTaskCount(summaryOutput.at(2), m_taskSummary.directoriesCount);
    fillTaskCount(summaryOutput.at(3), m_taskSummary.filesCount);
    //summaryOutput.removeLast();
    //qDebug() << "LAST " << summaryOutput.last();
    m_taskSummary.timeEnd = getDateTimeFromRobocopy(summaryOutput.last());
    //qDebug() << m_taskSummary.timeEnd;
    m_taskSummary.duration = std::chrono::seconds(m_taskSummary.timeEnd.secsTo(m_taskSummary.timeStarted));
}

std::filesystem::path RobocopyTask::jobFile() const
{
    return m_jobFile;
}

std::filesystem::path RobocopyTask::logFile() const
{
    return m_logFile;
}

bool RobocopyTask::mirrorMode() const
{
    return m_mirrorMode;
}

void RobocopyTask::setMirrorMode(bool newMirrorMode)
{
    m_mirrorMode = newMirrorMode;
}
