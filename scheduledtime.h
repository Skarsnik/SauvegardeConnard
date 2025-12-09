#pragma once
#include <QDate>

class ScheduledTime
{
public:
    enum class Month {
        January,
        February,
        Marth,
        April,
        June,
        Jully,
        August,
        September,
        October,
        November,
        Decemeber
    };
    ScheduledTime();
    QDateTime       fullDate;
    Qt::DayOfWeek   dayOfWeek;
    quint8          day;
    Month           month;
};

