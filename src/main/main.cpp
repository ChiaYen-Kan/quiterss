/* ============================================================
* QuiteRSS is a open-source cross-platform RSS/Atom news feeds reader
* Copyright (C) 2011-2021 QuiteRSS Team <quiterssteam@gmail.com>
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
* GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License
* along with this program.  If not, see <https://www.gnu.org/licenses/>.
* ============================================================ */
#include "globals.h"
#include "mainapplication.h"
#include "logfile.h"
#if defined(Q_OS_WIN)
#include <windows.h>
#endif

int main(int argc, char **argv)
{
  if (globals.logFileOutput_) {
    qInstallMessageHandler(LogFile::msgHandler);
  }

//  qputenv("QTWEBENGINE_CHROMIUM_FLAGS", "--disable-gpu --no-sandbox");
  qputenv("QTWEBENGINE_CHROMIUM_FLAGS", "--no-sandbox");
//  qputenv("QT_DEVICE_PIXEL_RATIO", "auto");

  //QApplication::setAttribute(Qt::AA_UseOpenGLES);
  //QApplication::setAttribute(Qt::AA_ShareOpenGLContexts);

#if defined(Q_OS_WIN)
  SetEnvironmentVariableW(L"CHROME_CRASHPAD_PIPE_NAME", nullptr);
#endif

  MainApplication app(argc, argv);

  if (app.isClosing())
    return 0;

  return app.exec();
}
