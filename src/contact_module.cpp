#include "contact_module.h"

#include <QDebug>
#include <QUuid>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QFile>

ContactModule::ContactModule(QObject *parent)
    : QObject(parent)
{
    loadContacts();
    qDebug() << "ContactModule: initialized with" << m_contacts.size() << "contacts";
}

QString ContactModule::addContact(const QString &name, const QString &logosKey) {
    QString id = generateId();
    Contact contact;
    contact.id = id;
    contact.name = name;
    contact.logosKey = logosKey;
    m_contacts[id] = contact;
    saveContacts();
    emit contactsChanged();
    qDebug() << "ContactModule: contact added" << id;
    return id;
}

QVariantList ContactModule::getContacts() const {
    QVariantList result;
    for (const auto &contact : m_contacts) {
        QVariantMap map;
        map["id"] = contact.id;
        map["name"] = contact.name;
        map["logosKey"] = contact.logosKey;
        result.append(map);
    }
    return result;
}

void ContactModule::deleteContact(const QString &id) {
    if (!m_contacts.contains(id)) return;
    m_contacts.remove(id);
    saveContacts();
    emit contactsChanged();
    qDebug() << "ContactModule: contact deleted" << id;
}

void ContactModule::initLogos(LogosAPI *logosAPIInstance) {
    Q_UNUSED(logosAPIInstance)
    qDebug() << "ContactModule: initLogos called";
}

QString ContactModule::generateId() {
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

void ContactModule::loadContacts() {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/contacts.json";
    QFile file(dataPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "ContactModule: no existing contacts file";
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (!doc.isArray()) return;

    for (const auto &contactVal : doc.array()) {
        if (!contactVal.isObject()) continue;
        auto obj = contactVal.toObject();
        Contact contact;
        contact.id = obj["id"].toString();
        contact.name = obj["name"].toString();
        contact.logosKey = obj["logosKey"].toString();
        if (!contact.id.isEmpty()) {
            m_contacts[contact.id] = contact;
        }
    }
    qDebug() << "ContactModule: loaded" << m_contacts.size() << "contacts";
}

void ContactModule::saveContacts() {
    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataPath);

    QJsonArray array;
    for (const auto &contact : m_contacts) {
        QJsonObject obj;
        obj["id"] = contact.id;
        obj["name"] = contact.name;
        obj["logosKey"] = contact.logosKey;
        array.append(obj);
    }

    QJsonDocument doc(array);
    QString filePath = dataPath + "/contacts.json";
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        qDebug() << "ContactModule: saved" << m_contacts.size() << "contacts to" << filePath;
    }
}
