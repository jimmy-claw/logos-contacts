#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QMap>

class LogosAPI;  // Forward declaration

/**
 * ContactModule — Contacts management for Logos UI plugin.
 *
 * Exposes contacts functionality to QML via setContextProperty("contactModule")
 * Uses file persistence for storage.
 */
class ContactModule : public QObject {
    Q_OBJECT

public:
    explicit ContactModule(QObject *parent = nullptr);

    Q_INVOKABLE QString addContact(const QString &name, const QString &logosKey);
    Q_INVOKABLE QVariantList getContacts() const;
    Q_INVOKABLE void deleteContact(const QString &id);

    void initLogos(LogosAPI *logosAPIInstance);

signals:
    void contactsChanged();
    void eventResponse(const QString &eventName, const QVariantList &args);

private:
    struct Contact {
        QString id;
        QString name;
        QString logosKey;
    };

    QMap<QString, Contact> m_contacts;
    LogosAPI *m_logosAPI = nullptr;

    QString generateId();
    void loadContacts();
    void saveContacts();
};
