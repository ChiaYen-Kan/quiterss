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
#ifndef WEBPAGE_H
#define WEBPAGE_H

#include <QNetworkAccessManager>
#include <QWebEngineFullScreenRequest>
#include <QWebEnginePage>
#include <QSslCertificate>

class WebPage : public QWebEnginePage
{
  Q_OBJECT
public:
  explicit WebPage(QWebEngineProfile *profile, QObject *parent);
  virtual ~WebPage();

  void disconnectObjects();

  virtual bool acceptNavigationRequest(QUrl const &url, QWebEnginePage::NavigationType type, bool isMainFrame);

  bool isLoading() const;

signals:
  void linkClicked(QUrl);

protected slots:
  QWebEnginePage *createWindow(QWebEnginePage::WebWindowType type);

private slots:
  void progress(int prog);
  void finished();
  void slotFullScreenRequested(QWebEngineFullScreenRequest fullScreenRequest);

private:
  int loadProgress_;
  bool isDummyPage = false;
};

#endif // WEBPAGE_H
