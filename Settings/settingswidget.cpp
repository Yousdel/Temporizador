#include "changeviewwidget.h"
#include "settings.h"
#include "settingswidget.h"
#include "ui_settingswidget.h"

#include <QDebug>
#include "changeaudiowidget.h"

SettingsWidget::SettingsWidget(QWidget *parent)
    : QWidget(parent, Qt::Window)
    , ui(new Ui::SettingsWidget)
{
    ui->setupUi(this);
    settings = new Settings(this);
    settings->readFromFile();
}

SettingsWidget::~SettingsWidget()
{
    delete ui;
}

void SettingsWidget::on_closePushButton_clicked()
{
    close();
}


void SettingsWidget::on_changeAudioPushButton_clicked()
{
    ChangeAudioWidget *d=
        new ChangeAudioWidget(this);
    d->setAudio(settings->audio());
    connect(d, &ChangeAudioWidget::widgetAccepted, [this, d](){
        settings->setAudio(d->audio());
        emit settingsChanged();
    });

    d->show();
}


void SettingsWidget::on_changeCountingSecondsViewPushButton_clicked()
{
    ChangeViewWidget *w = new ChangeViewWidget(this);
    w->setView(settings->view());
    connect(w, &ChangeViewWidget::widgetAccepted, [this, w](){
        settings->setView(w->view());
        emit settingsChanged();
    });
    w->show();
}

Settings *SettingsWidget::getSettings() const
{
    return settings;
}

