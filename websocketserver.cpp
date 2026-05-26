#include "websocketserver.h"
#include <QDebug>

WebSocketServer::WebSocketServer(quint16 port, QObject *parent)
    : QObject(parent)
{
    m_server = new QWebSocketServer("SimpleServer", QWebSocketServer::NonSecureMode, this);

    if (m_server->listen(QHostAddress::Any, port)) {
        qDebug() << "WebSocket сервер запущен на порту" << port;
        connect(m_server, &QWebSocketServer::newConnection, this, &WebSocketServer::onNewConnection);
    } else {
        qDebug() << "Ошибка запуска сервера:" << m_server->errorString();
    }
}

WebSocketServer::~WebSocketServer()
{
    m_server->close();
    qDeleteAll(m_clients);
}

void WebSocketServer::onNewConnection()
{
    QWebSocket *client = m_server->nextPendingConnection();

    if (client) {
        connect(client, &QWebSocket::disconnected, this, &WebSocketServer::onClientDisconnected);
        m_clients.append(client);

        qDebug() << "Клиент подключился. Всего клиентов:" << m_clients.size();
        emit clientConnected();
    }
}

void WebSocketServer::onClientDisconnected()
{
    QWebSocket *client = qobject_cast<QWebSocket *>(sender());

    if (client) {
        m_clients.removeAll(client);
        client->deleteLater();

        qDebug() << "Клиент отключился. Осталось клиентов:" << m_clients.size();
        emit clientDisconnected();
    }
}

void WebSocketServer::sendMessage(const QString &message)
{
    if (m_clients.isEmpty()) return;

    const QJsonObject obj = {
        {"type", message == "ALARM" || message == "NOTIFICATION" || message == "STOP"
                     ? "controlAlarm"
                     : "web_content"},
        {"payload", message}
    };

    const QString jsonMessage = QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));

    for (QWebSocket *client : std::as_const(m_clients)) {
        client->sendTextMessage(jsonMessage);
    }
}
