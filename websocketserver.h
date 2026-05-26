#pragma once

#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QJsonObject>
#include <QJsonDocument>


class WebSocketServer : public QObject
{
    Q_OBJECT
public:
    explicit WebSocketServer(quint16 port = 12345, QObject *parent = nullptr);
    ~WebSocketServer();

    Q_INVOKABLE void sendMessage(const QString &message);

signals:
    void clientConnected();
    void clientDisconnected();

private slots:
    void onNewConnection();
    void onClientDisconnected();

private:
    QWebSocketServer *m_server;
    QList<QWebSocket*> m_clients;
};

