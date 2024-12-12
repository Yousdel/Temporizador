#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QFile>
#include <QDir>


QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE


class QTimer;
class TextFilesCrypt;

class Widget : public QWidget
{
    Q_OBJECT

private:
    QDir d1;
    QString filename;
    TextFilesCrypt *f;

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_spinBox_editingFinished();

    void proceed();


    void on_pushButton_clicked();

    void play();

    void showBeginButton();

    void on_about_pushButton_clicked();
protected:
    virtual void closeEvent(QCloseEvent *event) override;

private:
    Ui::Widget *ui;
    QTimer *t, *t2;
    int secs,
    imageNumber=1;

    void openFile();
    void saveFile();
};
#endif // WIDGET_H
