#include "textfilescrypt.h"
#include "youcrypt.hpp"
#include <QFile>

TextFilesCrypt::TextFilesCrypt(int key1, int key2, int key3)
{
    cript=new YouCrypt();
    cript->setKeys(key1, key2, key3);
}

bool
TextFilesCrypt::encrypt(const QString &filename,
                        const QString &filename2)
{
    QFile a(filename);
    if (!a.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return false;
    }
    QString contenido=a.readAll().toStdString().c_str();
    a.flush();a.close();

    QString cCrypted=cript->encrypt(contenido);
    QFile b(filename2);
    if (!b.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    if (b.write( cCrypted.toStdString().c_str())==-0x1)
        return false;
    b.close();
    return true;
}

bool
TextFilesCrypt::decrypt(const QString &filename,
                        const QString &filename2)
{
    QFile a(filename);
    if (!a.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return false;
    }
    QByteArray contenido=a.readAll();
    a.flush();a.close();

    QString cDecrypted=cript->decrypt(contenido.toStdString().c_str());
    QFile b(filename2);
    if (!b.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;
    if (b.write( cDecrypted.toStdString().c_str())==-0x1)
        return false;
    b.close();
    return true;
}

bool
TextFilesCrypt::encryptContent(
        const QString &filename,
        const QString &content)
{
    QFile a(filename);
    if (!a.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        return false;
    }
    const
    QString
    contentEncr=
            cript->encrypt(content);
    a.write(contentEncr.toStdString().c_str());
    a.close();
    return true;
}

const QString &
TextFilesCrypt::decryptContent(const QString &filename)
{
    static
            QString
            result;
    result.clear();
    QFile a(filename);
    if (!a.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return result;
    }
    const
    QString contenido=a.readAll().toStdString().c_str();
    a.flush();a.close();
    result= cript->decrypt(contenido);
    return result;
}
