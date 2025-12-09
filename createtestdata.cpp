#include <QFile>
#include <QDebug>
#include <QDir>
#include <QFileInfo>

int    main(int ac, char*ag[])
{
    QStringList files;
    for (unsigned int i = 0; i < 50; i++)
    {
        files.append(QString("file_%1.txt").arg(i));
    }
    for (unsigned int i = 50; i < 500; i++)
    {
        files.append(QString("directory_%2/file_%1.txt").arg(i).arg((int)((i - 50) / 10)));
    }
    QFileInfo baseDirInfo(QString(ag[1]) + "Source/");

    qDebug() << "base path : " << baseDirInfo.absoluteFilePath();
    QString basePath = baseDirInfo.absoluteFilePath();
    for (const QString filePath : files)
    {
        QFileInfo fi(basePath + "/" + filePath);
        if (fi.absoluteDir().exists() == false)
        {
            qDebug() << "Creating" << fi.dir().absolutePath();
            QDir dir = fi.absoluteDir();
            dir.cdUp();
            dir.mkdir(fi.dir().dirName());
        }

        QFile file(basePath + "/" + filePath);
        if (file.open(QIODevice::WriteOnly) == false)
        {
            return 1;
        }
        file.resize(1024 * 1024);
        file.close();
    }
    return 0;
}
