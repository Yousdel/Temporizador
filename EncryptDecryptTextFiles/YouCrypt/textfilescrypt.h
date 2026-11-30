#ifndef TEXTFILESCRYPT_H
#define TEXTFILESCRYPT_H

class QString;
class YouCrypt;

class TextFilesCrypt
{

private:
    YouCrypt *cript;

public:
    /**
     * @brief En este constructor debe especificar 3 claves
     * numericas
     * ,aconsejo para key1 no usar numeros negativos
     * @param key1
     * @param key2
     * @param key3
     */
    TextFilesCrypt(int key1, int key2,int key3);

    /**
     * @brief retorna false si hay error al abrir archivo.
     * filename no puede ser un recurso de Qt, solo
     * rutas validas. filename2 es el archivo destino.
     */
    bool encrypt(const QString &filename,
                 const QString &filename2);

    /**
     * @brief filename no puede ser un recurso de Qt, solo
     * rutas validas. Filename2 es el archivo destino.
     */
    bool
    decrypt(const QString &filename,
            const QString &filename2);

    /**
     * @brief crear archivo (encriptado)
     * con un contenido a encriptar
     */
    bool
    encryptContent(const QString &filename,
            const QString &content);

    /**
     * @brief decriptar archivo (encriptado)
     * y devolver el contenido decriptado
     */
    const QString &
    decryptContent(const QString &filename);
};

#endif // TEXTFILESCRYPT_H
