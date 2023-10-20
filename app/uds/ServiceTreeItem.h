/****************************************************************************
**
** Copyright (C) 2016 The Qt Company Ltd.
** Contact: https://www.qt.io/licensing/
**
** This file is part of the examples of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:BSD$
** Commercial License Usage
** Licensees holding valid commercial Qt licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The Qt Company. For licensing terms
** and conditions see https://www.qt.io/terms-conditions. For further
** information use the contact form at https://www.qt.io/contact-us.
**
** BSD License Usage
** Alternatively, you may use this file under the terms of the BSD license
** as follows:
**
** "Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are
** met:
**   * Redistributions of source code must retain the above copyright
**     notice, this list of conditions and the following disclaimer.
**   * Redistributions in binary form must reproduce the above copyright
**     notice, this list of conditions and the following disclaimer in
**     the documentation and/or other materials provided with the
**     distribution.
**   * Neither the name of The Qt Company Ltd nor the names of its
**     contributors may be used to endorse or promote products derived
**     from this software without specific prior written permission.
**
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
** "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
** LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
** A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
** OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
** DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
** THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
** OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE."
**
** $QT_END_LICENSE$
**
****************************************************************************/

#ifndef SERVICETREEITEM_H
#define SERVICETREEITEM_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QList>
#include <QVariant>
#include <QVector>
#include "udsserviceobject.h"
#include "xcommtype.h"
//! [0]
class ServiceTreeItem
{
public:
    ServiceTreeItem(ServiceObject* serviceObject, ServiceTreeItem *parent = nullptr);
    ServiceTreeItem(const QVector<QVariant> &itemData, ServiceTreeItem *parent = nullptr);
    ~ServiceTreeItem();

    ServiceTreeItem *child(int row);
    int childCount() const;
    int childNumber() const;
    int columnCount() const;
    QVariant data(int column) const;
    int row() const;
    ServiceTreeItem *parentItem();
    ServiceTreeItem *deleteItem(int row);
    ServiceObject *itemData() const;

    void clear();

    bool isChecked() const;
    void setIsChecked(bool isChecked);

    bool setData(int column, const QVariant &value);
    bool removeChildren(int position, int count);
    bool insertChildren(int position, int count, int columns);
    bool insertItem(int position, ServiceTreeItem *item);
    int getServiceIndex(UdsServiceObject *service);
private:

    QList<ServiceTreeItem*> m_childItems;
    ServiceObject* m_serviceObject = nullptr;
    QVector<QVariant> m_itemData;

    ServiceTreeItem *m_parentItem;

    bool m_isChecked = true;

    // ServiceObject interface
public:
//    QList<ServiceTreeItem *> getChildList() { return m_childItems; };
    // para isGrouped used to judge if need to send test present first,
    // both sending single service or group services all need to just one 3E service first
    // -1 means this service is not in one group, other means this service index in group
    int sendCmd(QByteArray &ret, int delay, UdsSendThreadState &state, int groupIndex = -1);
    void serviceUpdateStateAndSendLogBeforeSendCmd(ServiceObject *service);
    void serviceUpdateStateAndSendLogAfterSendCmd(QByteArray &ret, int &state, ServiceObject *service, bool isCallingBySelf);
    const QList<ServiceTreeItem *> &childItems() const;
};
//! [0]

#endif // TREEITEM_H
