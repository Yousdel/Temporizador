#ifndef TIMEDISPLAYLABEL_H
#define TIMEDISPLAYLABEL_H

#include "itimedisplaywidget.h"

#include <QLabel>

/**
 * @brief Display del tiempo basado en QLabel
 */
class TimeDisplayLabel : public ITimeDisplayWidget
{
public:
    TimeDisplayLabel(QWidget *parent);

    void initialize();
    void showNextTime() ;
    void showStoppedMessage();
    void showTimeCompletedMessage();

private:
    QLabel *lab = nullptr;
};

#endif // TIMEDISPLAYLABEL_H
