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
    if (m_clients.isEmpty()) {
        qDebug() << "Нет подключенных клиентов для отправки:" << message;
        return;
    }

    qDebug() << "Отправляю сообщение:" << message;

    for (QWebSocket *client : m_clients) {
        client->sendTextMessage(message);
    }
}
