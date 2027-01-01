//------------------------------------------------------+----------------------
// juego de la vida     Link to µMup07 text editor      | (c) Epi MG, 2026-2027
//------------------------------------------------------+----------------------
#include <QLocalServer>
#include <QLocalSocket>
#include <QStringList>
#include <stdio.h>
#include "jdlv.h"
#include "elmundo.h"
#include "elenlace.h"
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
elEnlace::elEnlace (QString name, jdlvFrame *mainFrame)
                 : QObject(mainFrame), frame(mainFrame),
                         server(new QLocalServer(this))
{
  QLocalServer::removeServer(name); // remove stale socket file (after crash)
  if (server->listen(name))
    connect(server, SIGNAL(newConnection()), this, SLOT(newConnection()));
  else
    fprintf(stderr, "jdlv: cannot link(%s): %s\n", name.uStr(),
                                  server->errorString().uStr());
}
void elEnlace::newConnection() // - - - - - - - - - - - - - - - - - - - - - - -
{
  QLocalSocket *sock;
  while ((sock = server->nextPendingConnection()) != NULL) {
    connect(sock, SIGNAL(readyRead()),    this, SLOT(readRequests()));
    connect(sock, SIGNAL(disconnected()), sock, SLOT(deleteLater()) );
} }
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
void elEnlace::readRequests()
{
  QLocalSocket *sock = qobject_cast<QLocalSocket*>(sender()); if (!sock) return;
  QByteArray buf = sock->property("buf").toByteArray() + sock->readAll();
  int nul;
  while ((nul = buf.indexOf('\0')) >= 0) {
    QByteArray reply = process(QString::fromUtf8(buf.left(nul))).toUtf8();
    reply.append('\0');  sock->write(reply);
    buf.remove(0, nul+1);
  }
  sock->setProperty("buf", buf); // Incomplete request is kept in socket's
}                                // "buf" property, until NUL byte arrives
//-----------------------------------------------------------------------------
class StringSaver : public elSalvador // collects saved RLE lines in a string
{
public: StringSaver(elMundo& world) : elSalvador(world) { }
  virtual void flush (QString line)
  {
    contents += line + "\n";
  }
  QString contents;
};
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
QString elEnlace::process (QString request)
{
  if (request.startsWith(':')) {
    QString cmd = request.trimmed();
    if (cmd == ":clear") {
      frame->ClearTheWorld(Utf8("µMup07"));
      frame->getPrimeWorld()->pasteBegin(); return "ok";
    }
    else if (cmd == ":eof") {
      frame->ShowTheWorld();
      frame->getPrimeWorld()->pasteEnd();   return "ok";
    }
    else if (cmd == ":world") {
      StringSaver saver(*frame->getPrimeWorld());
      saver.save(true);    return saver.contents;
    }
    else return QString("?%1").arg(cmd);
  }
  bool ended = false; // multi-line data is fed line by line (as from file)
  QStringList lines = request.split('\n');
  for (int i = 0; i < lines.size(); i++) {
    QString line = lines[i];
    ended = frame->getPrimeWorld()->pasteLine(line.trimmed());
  }
  return ended ? "!" : "+";
}
//-----------------------------------------------------------------------------
