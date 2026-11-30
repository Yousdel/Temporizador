#include "files.h"



Files::Files()
{

}

const QString
&Files::onlyName(const QString &entireFileName)
{
    static QString s;
    s.clear();
    const int idx = entireFileName.lastIndexOf("/");

    s.append(entireFileName.mid(idx+0x1));
    QString extension; int idx2 = entireFileName.lastIndexOf(".");
    if (idx2 == -0x1){
        extension = "";
        s="";
        return s;
    }
    else
        extension = entireFileName.mid(idx2);
    s.remove(s.indexOf(extension), extension.length()); //quitar la extension
    return s;
}

const QString
&Files::onlyExtension(const QString &entireFileName)
{
    static
    QString extension; int idx2 = entireFileName.lastIndexOf(".");
    if (idx2 == -0x1){
        extension = "";
    }
    else
        extension = entireFileName.mid(idx2);
    return extension;
}

const QString
&Files::onlyPath(const QString &entireFileName)
{
    static QString s;
    s.clear();
    const QString onlyname=onlyName(entireFileName);
    if (onlyname.isEmpty())
        s.append(entireFileName);
    else
        s.append(entireFileName.split(onlyname).at(0x0));
    return s;
}
