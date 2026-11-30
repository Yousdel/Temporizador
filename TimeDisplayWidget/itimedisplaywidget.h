#ifndef ITIMEDISPLAYWIDGET_H
#define ITIMEDISPLAYWIDGET_H

#include <QWidget>

/**
 * @brief Interfaz comun para todas los widgets que muestran en tiempo restante
 */
class ITimeDisplayWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ITimeDisplayWidget(QWidget *parent = nullptr)
        : QWidget{parent}
    {

    }

    virtual void initialize() = 0;
    virtual void showNextTime() = 0;
    virtual void showStoppedMessage() = 0;
    virtual void showTimeCompletedMessage() = 0;

    void setSecs(int newSecs)
    {
        secs = newSecs;
    }

    int getSecs() const;

private:
    int secs = 0;

signals:
};

inline int ITimeDisplayWidget::getSecs() const
{
    return secs;
}

#endif // ITIMEDISPLAYWIDGET_H
