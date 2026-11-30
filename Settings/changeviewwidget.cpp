#include "changeviewwidget.h"
#include "ui_changeviewwidget.h"

ChangeViewWidget::ChangeViewWidget(QWidget *parent)
    : QWidget(parent, Qt::Window)
    , ui(new Ui::ChangeViewWidget)
{
    ui->setupUi(this);
}

ChangeViewWidget::~ChangeViewWidget()
{
    delete ui;
}

int ChangeViewWidget::view() const
{
    return m_view;
}

void ChangeViewWidget::setView(int newView)
{
    m_view = newView;
    if (m_view==0x0){
        ui->radioButton->setChecked(true);
    } else {
        ui->radioButton_2->setChecked(true);
    }
}

void ChangeViewWidget::on_radioButton_clicked()
{
    setView(0);
    emit widgetAccepted();
    close();
}


void ChangeViewWidget::on_radioButton_2_clicked()
{
    setView(1);
    emit widgetAccepted();
    close();
}


void ChangeViewWidget::on_pushButton_clicked() // cancelar
{
    close();
}

