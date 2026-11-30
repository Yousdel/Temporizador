#include "Settings/settingswidget.h"
#include "mainmenuwidget.h"
#include "ui_mainmenuwidget.h"

#include <EncryptDecryptTextFiles/AboutWidget/aboutwidget.h>
#include <QDebug>

MainMenuWidget::MainMenuWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainMenuWidget), settings(new Settings(this))
{
    ui->setupUi(this);
}

MainMenuWidget::~MainMenuWidget()
{
    delete ui;
}

void MainMenuWidget::on_settingsButton_clicked()
{
    SettingsWidget *w = new SettingsWidget(this);
    connect(w, &SettingsWidget::settingsChanged , this, &MainMenuWidget::onSettingsChanged);

    w->show();
}


void MainMenuWidget::on_aboutBtn_clicked()
{
    AboutWidget *w = new AboutWidget(this);
    w->setIconFilename(":/images/icon.ico");
    w->setAppNameString("Temporizador v.2.2");

    w->show();
}

void MainMenuWidget::onSettingsChanged()
{
    QObject *o = sender();
    SettingsWidget *sender = qobject_cast<SettingsWidget *>(o);
    if (sender == nullptr){
        qDebug() << "sender == nullptr";
        return;
    }
    settings->setAudio(sender->getSettings()->audio());
    settings->setView(sender->getSettings()->view());

    qDebug() << "audio:" << settings->audio();
    qDebug() << "view:" << settings->view();

    settings->saveToFile();

    emit settingsChanged();
}

Settings *MainMenuWidget::getSettings() const
{
    return settings;
}

void MainMenuWidget::setSettings(const Settings &newSettings)
{
    if (*settings == newSettings)
        return;
    *settings = newSettings;
    emit settingsChanged();
}

