#ifndef CHANGEVIEWWIDGET_H
#define CHANGEVIEWWIDGET_H

#include <QWidget>

namespace Ui {
class ChangeViewWidget;
}

class ChangeViewWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChangeViewWidget(QWidget *parent = nullptr);
    ~ChangeViewWidget();

    int view() const;
    void setView(int newView);

private:
    Ui::ChangeViewWidget *ui;
    int m_view = 1;

signals:
    void widgetAccepted();
private slots:
    void on_radioButton_clicked();
    void on_radioButton_2_clicked();
    void on_pushButton_clicked();
};

#endif // CHANGEVIEWWIDGET_H
