#include "chatserver.h"
#include "serverworker.h"           //这个添加是为了tcp

ChatServer::ChatServer(QObject *parent)
    : QTcpServer{parent}
{}
