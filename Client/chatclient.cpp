#include "chatClient.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>

chatClient::chatClient(QObject *parent)
    : QObject{parent}
{
    m_Client = new QTcpSocket(this);        // 一个tcp链接

    connect(m_Client, &QTcpSocket::connected, this, &chatClient::connected);
    connect(m_Client, &QTcpSocket::readyRead, this, &chatClient::onReadyRead);
}



void chatClient::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(m_Client);
    socketStream.setVersion(QDataStream::Qt_5_12);
    // 持续读取
    for (;;) {
        socketStream.startTransaction();
        socketStream >> jsonData;
        if (socketStream.commitTransaction()){
            //            emit messageReceived(QString::fromUtf8(jsonData));

            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
            if(parseError.error ==QJsonParseError::NoError){
                if (jsonDoc.isObject()) {// 查看是否有解析出来的
                    emit jsonReceived(jsonDoc.object());

                }
            }
        }
        else{
            break;
        }
    }
}

void chatClient::sendMessage(const QString &text, const QString &type)
{
    if (m_Client->state() != QAbstractSocket::ConnectedState)
        return;

    if (!text.isEmpty()){
        // create a QDataStream operating on the socket
        QDataStream serverStream(m_Client);
        serverStream.setVersion(QDataStream::Qt_5_12);

        // Create the JsoN we want to send
        QJsonObject message;
        message["type"] = type;
        message["text"] = text;

        // send the JSON using QDataStream
        serverStream << QJsonDocument(message).toJson();
    }
}

void chatClient::connectToServer(const QHostAddress &address, quint16 port)
{
    m_Client->connectToHost(address,port);
}

void chatClient::disconnectFromHost()
{
    m_Client->disconnectFromHost();
}
