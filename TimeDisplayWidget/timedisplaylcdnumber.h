#ifndef TIMEDISPLAYLCDNUMBER_H
#define TIMEDISPLAYLCDNUMBER_H

#include "itimedisplaywidget.h"

#include <QLCDNumber>
#include <QLabel>

class TimeDisplayLCDNumber : public ITimeDisplayWidget
{
public:
    TimeDisplayLCDNumber(QWidget *parent);

    void initialize();
    void showNextTime();
    void showStoppedMessage();
    void showTimeCompletedMessage();

private:
    QLCDNumber *lcdNumber = nullptr;
    QLabel *lab = nullptr;
    void showMinus();
};

#endif // TIMEDISPLAYLCDNUMBER_H
