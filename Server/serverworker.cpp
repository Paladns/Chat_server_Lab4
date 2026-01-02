#include "serverworker.h"

ServerWorker::ServerWorker(QObject *parent)
    : QObject{parent}
{
    m_socket = new QTcpSocket(this);
}
