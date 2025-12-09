#include <qt_windows.h>
#include "utils.h"

DriveInfos  getDriveInfos(QString path)
{
    /*WCHAR szVolumeName[256] ;
    WCHAR szFileSystemName[256];
    DWORD dwSerialNumber = 0;
    DWORD dwMaxFileNameLength=256;
    DWORD dwFileSystemFlags=0;
    bool ret = GetVolumeInformation( (WCHAR *) tdrive.utf16(),szVolumeName,256,&dwSerialNumber,&dwMaxFileNameLength,&dwFileSystemFlags,szFileSystemName,256);
    if(!ret)return QString("");
    QString vName=QString::fromUtf16 ( (const ushort *) szVolumeName) ;
    vName.trimmed();*/
    return DriveInfos();
}
