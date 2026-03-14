#include "contact_ui_component.h"
#include "contact_module.h"

#include <QQuickWidget>
#include <QQmlContext>

QWidget* ContactUIComponent::createWidget(LogosAPI* logosAPI) {
    auto* quickWidget = new QQuickWidget();
    quickWidget->setMinimumSize(800, 600);
    quickWidget->setResizeMode(QQuickWidget::SizeRootObjectToView);

    // Create the C++ backend and parent it to the widget (auto-cleanup)
    auto* backend = new ContactModule();
    backend->setParent(quickWidget);

#ifdef LOGOS_CORE_AVAILABLE
    if (logosAPI) {
        backend->initLogos(logosAPI);
    }
#endif

    // Expose the backend to QML as "contactModule"
    // TODO: Change "contactModule" to match your module's name
    quickWidget->rootContext()->setContextProperty("contactModule", backend);

    // Load the main QML file from the embedded resource
    // TODO: Update the resource path prefix to match contact_ui.qrc
    quickWidget->setSource(QUrl("qrc:/contact_module/MainView.qml"));

    return quickWidget;
}

void ContactUIComponent::destroyWidget(QWidget* widget) {
    delete widget;
}
