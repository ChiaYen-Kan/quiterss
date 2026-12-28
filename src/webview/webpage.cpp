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
#include "webpage.h"

#include "mainapplication.h"

#include <QAction>
#include <QDesktopServices>
#include <QNetworkRequest>
#include "WebView.h"

WebPage::WebPage(QWebEngineProfile *profile, QObject *parent)
  : QWebEnginePage(profile, parent)
  , loadProgress_(-1)
{
  action(QWebEnginePage::Forward)->setVisible(false);
  action(QWebEnginePage::Back)->setVisible(false);
  action(QWebEnginePage::OpenLinkInThisWindow)->setVisible(false);
  action(QWebEnginePage::OpenLinkInNewWindow)->setVisible(false);
  action(QWebEnginePage::OpenLinkInNewTab)->setVisible(false);
  action(QWebEnginePage::OpenLinkInNewBackgroundTab)->setVisible(false);
  action(QWebEnginePage::ViewSource)->setVisible(false);
  action(QWebEnginePage::DownloadLinkToDisk)->setVisible(false);
  action(QWebEnginePage::DownloadImageToDisk)->setVisible(false);

  connect(this, SIGNAL(loadProgress(int)), this, SLOT(progress(int)));
  connect(this, SIGNAL(loadFinished(bool)), this, SLOT(finished()));
}

WebPage::~WebPage()
{
}

void WebPage::disconnectObjects()
{
  disconnect(this);
}

bool WebPage::acceptNavigationRequest(QUrl const &url, QWebEnginePage::NavigationType type, bool isMainFrame)
{
  if (isDummyPage)
  {
    emit linkClicked(url);
    this->deleteLater();
    return false;
  }

  if (type == QWebEnginePage::NavigationTypeLinkClicked)
  {
    QTimer::singleShot(500, this, [this, url]() {
      emit linkClicked(url);
    });

    return false;
  }

  return QWebEnginePage::acceptNavigationRequest(url, type, isMainFrame);
}

QWebEnginePage *WebPage::createWindow(WebWindowType type)
{
  Q_UNUSED(type);

  auto *profile = mainApp->getWebEngineProfile();

  auto page = new WebPage(profile, this);
  page->isDummyPage = true;

  connect(page, &WebPage::linkClicked, this, [this, page](const QUrl& url) {
    emit linkClicked(url);
    page->deleteLater();
  });

  return page;
}

bool WebPage::isLoading() const
{
  return loadProgress_ < 100;
}

void WebPage::progress(int prog)
{
  loadProgress_ = prog;
}

void WebPage::finished()
{
  progress(100);
}

void WebPage::slotFullScreenRequested(QWebEngineFullScreenRequest fullScreenRequest)
{
  fullScreenRequest.accept();
  mainApp->mainWindow()->webViewFullScreen(fullScreenRequest.toggleOn());
}
