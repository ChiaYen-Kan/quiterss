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
#include "webview.h"
#include "webpage.h"

#include <QApplication>
#include <QInputEvent>
#include <QDebug>
#include <QDrag>
#include <QMimeData>
#include "mainapplication.h"

WebView::WebView(QWidget *parent)
  : QWebEngineView(parent)
  , buttonClick_(0)
  , isLoading_(false)
{
//  setContextMenuPolicy(Qt::CustomContextMenu);
  auto *profile = mainApp->getWebEngineProfile();

  auto page = new WebPage(profile, this);
  setPage(page);

  QPalette pal(qApp->palette());
  pal.setColor(QPalette::Base, Qt::white);
  setPalette(pal);

  connect(this, SIGNAL(loadStarted()), this, SLOT(slotLoadStarted()));
  connect(this, SIGNAL(loadProgress(int)), this, SLOT(slotLoadProgress(int)));
  connect(this, SIGNAL(loadFinished(bool)), this, SLOT(slotLoadFinished()));
}

void WebView::disconnectObjects()
{
  disconnect(this);
}

void WebView::slotLoadStarted()
{
  isLoading_ = true;
}

void WebView::slotLoadProgress(int value)
{
  Q_UNUSED(value);
}

void WebView::slotLoadFinished()
{
  isLoading_ = false;
}

//QWebEngineView *WebView::createWindow(QWebEnginePage::WebWindowType type)
//{
//  return nullptr;
//}
