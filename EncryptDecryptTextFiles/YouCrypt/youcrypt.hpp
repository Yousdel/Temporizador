#ifndef YOUCRYPT_H
#define YOUCRYPT_H

#include <QString>

class YouCrypt
{
public:
    YouCrypt() {}
    void setKeys(int key1,
                 int key2,
                 int key3)
    {
        _key1=key1;
        _key2=key2;
        _key3=key3;
    }

    QString encrypt(QString s);

    QString decrypt(QString s);

    void setPassword(const QString &password){
        m_password = password;
    }
private:
    int _key1, _key2, _key3;
    QString m_password;
};

#endif // YOUCRYPT_H

QString YouCrypt::encrypt(QString s){
    QString res;
    for (auto c : s) {
        char c2 = c.toLatin1();
        res += c2 + _key1;
        res += c2 + _key2 ;
        res += c2 + _key3;
    }
    return res;
}

QString YouCrypt::decrypt(QString s){
    QString res; int i=0;
    for (auto c : s) {
        if (i % 0x3) {++i; continue;}
        char c2 = c.toLatin1();
        res += c2 - _key1;
        ++i;
    }
    return res;
}

