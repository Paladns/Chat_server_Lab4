#include "serverworker.h"
#include <QDataStream>
#include <QJsonObject>
#include <QJsonDocument>

ServerWorker::ServerWorker(QObject *parent)
    : QObject{parent}
{
    m_socket = new QTcpSocket(this);

    connect(m_socket,&QTcpSocket::readyRead,this,&ServerWorker::onReadyRead);
    connect(m_socket,&QTcpSocket::disconnected,this,&ServerWorker::disconnectFromClient);
}


bool ServerWorker::setSocketDescriptior(qintptr socketDescriptor)
{
    return m_socket->setSocketDescriptor(socketDescriptor);
}

QString ServerWorker::userName()
{
    return m_userName;
}

void ServerWorker::setUserName(QString user)
{
    m_userName = user;
}

void ServerWorker::onReadyRead()
{
    QByteArray jsonData;
    QDataStream socketStream(m_socket);
    socketStream.setVersion(QDataStream::Qt_5_12);
    // start an infinite loop
    for (;;) {
        socketStream.startTransaction();
        socketStream >>jsonData;
        if (socketStream.commitTransaction()){
            //            emit logMessage(QString::fromUtf8(jsonData));
            //            sendMessage("I recieved message");

            QJsonParseError parseError;
            const QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
            if(parseError.error ==QJsonParseError::NoError){
                if (jsonDoc.isObject()) {// 解析得到json文件就把 信号发送出去
                    emit logMessage(QJsonDocument(jsonDoc).toJson(QJsonDocument::Compact));
                    emit jsonReceived(this,jsonDoc.object());// parse the JSON
                }
            }

        }else{
            break;
        }
    }
}

void ServerWorker::sendMessage(const QString &text, const QString &type)
{
    if (m_socket->state() != QAbstractSocket::ConnectedState)
        return;

    if (!text.isEmpty()){
        // create a QDataStream operating on the socket
        QDataStream serverStream(m_socket);
        serverStream.setVersion(QDataStream::Qt_5_12);

        // Create the JsoN we want to send
        QJsonObject message;
        message["type"] = type;
        message["text"] = text;

        // send the JSON using QDataStream
        serverStream << QJsonDocument(message).toJson();
    }
}

void ServerWorker::sendJson(const QJsonObject &json)
{
    const QByteArray jsonData = QJsonDocument(json).toJson(QJsonDocument::Compact);
    emit logMessage(QLatin1String("Sending to ")+ userName() + QLatin1String(" - ")+QString::fromUtf8(jsonData));

    QDataStream socketStream(m_socket);
    socketStream.setVersion(QDataStream::Qt_5_7);
    socketStream << jsonData;
}
