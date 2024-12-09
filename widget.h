#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE


class QTimer;


class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_spinBox_editingFinished();

    void proceed();


    void on_pushButton_clicked();

    void play();

    void showBeginButton();

private:
    Ui::Widget *ui;
    QTimer *t, *t2;
    int secs,
    imageNumber=1;
};
#endif // WIDGET_H
