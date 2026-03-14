#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>

#include "contact_module.h"

#include <interface.h>
#include <logos_api.h>

/**
 * ContactModulePlugin — Headless logoscore plugin wrapper.
 *
 * Loaded by logos_host as a shared library. Wraps ContactModule and exposes its
 * methods via QtRO (Qt Remote Objects) for other modules and the QML UI to call.
 *
 * Must NOT use Qt Quick, QML engine, or any GUI classes — only Qt Core/Qml/RemoteObjects.
 */
class ContactModulePlugin : public QObject, public PluginInterface {
    Q_OBJECT
#ifndef CONTACT_MODULE_UI_BUILD
    Q_PLUGIN_METADATA(IID PluginInterface_iid FILE "metadata.json")
#endif
    Q_INTERFACES(PluginInterface)

public:
    explicit ContactModulePlugin(QObject *parent = nullptr);

    // ── PluginInterface ─────────────────────────────────────────────────────
    [[nodiscard]] QString name() const override { return QStringLiteral("contact_module"); }
    Q_INVOKABLE QString version() const override { return QStringLiteral("0.1.0"); }
    Q_INVOKABLE void initLogos(LogosAPI *api);

    Q_INVOKABLE QString addContact(const QString &name, const QString &logosKey);
    Q_INVOKABLE QVariantList getContacts() const;
    Q_INVOKABLE void deleteContact(const QString &id);

signals:
    void eventResponse(const QString &eventName, const QVariantList &args);

private:
    ContactModule *m_module = nullptr;
    LogosAPI *m_logosAPI = nullptr;
};
