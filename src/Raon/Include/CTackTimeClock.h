#ifndef CTACKTIMECLOCK_H
#define CTACKTIMECLOCK_H

#include <QTime>

class CTackTimeClock
{
public:
    CTackTimeClock();
    ~CTackTimeClock();

public:
    bool    m_bRunning;
    QTime   m_qTime;
    int     m_nTackTime;

public:
    void    StartClock(void);
    void    EndClock(void);
    int     GetCurrentTack(); 
    QString GetCurrentTime();
};

#endif // CTACKTIMECLOCK_H
