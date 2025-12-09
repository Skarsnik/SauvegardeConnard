#pragma once
#include "backuptask.h"

class DummyTask : public BackupTask
{
    Q_OBJECT
public:
    explicit DummyTask(QObject *parent = nullptr);

    // BackupTask interface
public:
    void prepare();
    void run();
};

