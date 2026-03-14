#include "contact_module_plugin.h"

#include <QDebug>

ContactModulePlugin::ContactModulePlugin(QObject *parent)
    : QObject(parent)
    , m_module(new ContactModule(this))
{
    connect(m_module, &ContactModule::eventResponse,
            this, &ContactModulePlugin::eventResponse);
}

void ContactModulePlugin::initLogos(LogosAPI *api) {
    m_logosAPI = api;
    logosAPI = api;  // PluginInterface base-class field

    if (!m_logosAPI) {
        qWarning() << "ContactModulePlugin: initLogos called with null LogosAPI";
        return;
    }

    m_module->initLogos(api);
    qInfo() << "ContactModulePlugin: initLogos done. version:" << version();
}

QString ContactModulePlugin::addContact(const QString &name, const QString &logosKey) {
    return m_module->addContact(name, logosKey);
}

QVariantList ContactModulePlugin::getContacts() const {
    return m_module->getContacts();
}

void ContactModulePlugin::deleteContact(const QString &id) {
    m_module->deleteContact(id);
}
