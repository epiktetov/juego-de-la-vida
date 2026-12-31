//------------------------------------------------------+----------------------
// juego de la vida     Link to µMup07 text editor      | (c) Epi MG, 2026
//------------------------------------------------------+----------------------
#ifndef EL_ENLACE_H_INCLUDED
#define EL_ENLACE_H_INCLUDED
#include <QObject>
#include <QString>
class QLocalServer;
class jdlvFrame;
//- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
// Started with "-link <name>" option, jdlv listens on local socket <name>
// (named pipe on Windows, Unix domain socket elsewhere). Protocol: request
// and response are UTF-8 strings, each terminated by NUL ('\0') byte:
//
//   ":clear" - clear the world (stop playing, reset rules),  response "ok"
//   ":eof"   - end of pattern data, show the world,          response "ok"
//   ":world" - get primeWorld content,  response is RLE (with colors) text
//   other    - pattern data (one or more lines), parsed as if read from file:
//              response is "+" (more lines can be added) or "!" (RLE ended)
//
class elEnlace : public QObject
{
  Q_OBJECT  jdlvFrame     *frame;
            QLocalServer *server;
public:
  elEnlace(QString name, jdlvFrame *mainFrame);
  QString             process(QString request);
public slots:
  void newConnection();
  void readRequests ();
};
/*---------------------------------------------------------------------------*/
#endif                                               /* EL_ENLACE_H_INCLUDED */
