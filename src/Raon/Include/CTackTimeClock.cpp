#include "CTackTimeClock.h"

CTackTimeClock::CTackTimeClock()
{
    m_bRunning = FALSE;
    m_nTackTime = 0;
}


CTackTimeClock::~CTackTimeClock()
{

}

void CTackTimeClock::StartClock(void)
{
    m_bRunning = TRUE;
    m_qTime.start();
}

void CTackTimeClock::EndClock(void)
{
    m_bRunning = FALSE;
    m_nTackTime = m_qTime.elapsed();
}

int CTackTimeClock::GetCurrentTack(void)
{
    int nValue;

    nValue = m_qTime.elapsed();
    return nValue;
}


QString CTackTimeClock::GetCurrentTime()
{
       QString strCurTime;
       QTime qTime = QTime::currentTime();

       strCurTime = qTime.toString("hh:mm:ss.zzz");
       return strCurTime;
}

