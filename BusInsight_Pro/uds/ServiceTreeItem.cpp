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

/*
    treeitem.cpp

    A container for items of data supplied by the simple tree model.
*/

#include <QStringList>
#include "servicetreeitem.h"
#include <QDebug>
#include <windows.h>

/// @date: 2023.08.30 change by name
/// @brief:

//! [0]
ServiceTreeItem::ServiceTreeItem(ServiceObject* serviceObject, ServiceTreeItem *parent)
{
    m_serviceObject = serviceObject;
    m_parentItem = parent;
    m_itemData.append(serviceObject->serviceName());
    m_itemData.append(serviceObject->state());
}

ServiceTreeItem::ServiceTreeItem(const QVector<QVariant> &itemData, ServiceTreeItem *parent)
{
    m_parentItem = parent;
    m_itemData = itemData;
}
//! [0]

//! [1]
ServiceTreeItem::~ServiceTreeItem()
{
    qDeleteAll(m_childItems);
}
//! [1]

//! [2]

//! [2]

//! [3]
ServiceTreeItem *ServiceTreeItem::child(int row)
{
//    qInfo()<<row<<m_childItems.size();
//    if (m_childItems.size() > row)
//        return m_childItems.value(row);

    if (row >= 0 && row < m_childItems.size()) {
        return m_childItems.value(row);
    } else {
        return nullptr;
    }
}
//! [3]

//! [4]
int ServiceTreeItem::childCount() const
{
    return m_childItems.count();
}

int ServiceTreeItem::childNumber() const
{
    if (m_parentItem) {
        return m_parentItem->m_childItems.indexOf(const_cast<ServiceTreeItem*>(this));
    }
    return 0;
}
//! [4]

//! [5]
int ServiceTreeItem::columnCount() const
{
    return m_itemData.count();
}
//! [5]

//! [6]
QVariant ServiceTreeItem::data(int column) const
{
    if (m_serviceObject != nullptr) {
        if (column == 0) {
            return m_serviceObject->serviceName();
        } else if (column == 1 &&
                   m_serviceObject->getType() != ADD_NEW_SERVICE
                   && m_serviceObject->getType() != ServiceGroup) {
            return m_serviceObject->state();
        }
    } else {
        return m_itemData.value(column);
    }
    return QVariant();
}
//! [6]

//! [7]
ServiceTreeItem *ServiceTreeItem::parentItem()
{
    return m_parentItem;
}

ServiceTreeItem *ServiceTreeItem::deleteItem(int row)
{
    return m_childItems.takeAt(row);
}

ServiceObject *ServiceTreeItem::itemData() const
{
    return m_serviceObject;
}

void ServiceTreeItem::clear()
{
    //qDeleteAll(m_childItems);
    for (int i = m_childItems.size() - 1; i >= 0; i--) {
        delete m_childItems.at(i);
    }
    m_childItems.clear();
}

bool ServiceTreeItem::isChecked() const
{
    return m_isChecked;
}

void ServiceTreeItem::setIsChecked(bool isChecked)
{
    m_isChecked = isChecked;
}

bool ServiceTreeItem::setData(int column, const QVariant &value)
{
    if (column < 0 || column > m_itemData.size()) {
        return false;
    }
    m_itemData[column] = value;
    return true;
}

bool ServiceTreeItem::removeChildren(int position, int count)
{
    if (position < 0 || (position + count > m_childItems.size())) {
        return false;
    }
    for (int row = 0; row < count; row++) {
        m_childItems.takeAt(position);
    }
    return true;
}

bool ServiceTreeItem::insertItem(int position, ServiceTreeItem *item)
{
    // root item and group item size is different
    if (position < 0 || position > m_childItems.size()) return false;
    m_childItems.insert(position, item);
    return true;
}

bool ServiceTreeItem::insertChildren(int position, int count, int columns)
{
    if (position < 0 || position > m_childItems.size()) {
        return false;
    }
    for (int row = 0; row < count; row++) {
        QVector<QVariant> data(columns);
        ServiceTreeItem *item = new ServiceTreeItem(data, this);
        m_childItems.insert(position, item);
    }
    return true;
}

int ServiceTreeItem::sendCmd(QByteArray &ret, int delay, UdsSendThreadState &state, int groupIndex)
{
    int tempState = UDSReply::TimeoutError;

    if (itemData()->getType() != ServiceGroup && itemData()->isEnabled()) {
        // when this item is a single item or first item in a group
        if (groupIndex < 1) {
            tempState = itemData()->sendCyclicTesterPresentOnce();
            if (tempState != static_cast<int>(UDSReply::NoError)) {
                return tempState;
            }
        }

        // send cmd
        return itemData()->sendCmd(ret);
    } else {
        // send group log before send
        serviceUpdateStateAndSendLogBeforeSendCmd(nullptr);
        qInfo() << "group first";

        for (int i = 0; i < childCount(); i++) {
            // send cmd
            if (state == STOPPED)
                break;
            if (!child(i)->itemData()->isEnabled()) {
                continue;
            }
            tempState = child(i)->sendCmd(ret, delay, state, i);
            if (tempState != static_cast<int>(UDSReply::NoError)) {
                break;
            }
            if (i != childCount() - 1)
                Sleep(delay);  //wj; set service interval
        }
        // send group log after send
        serviceUpdateStateAndSendLogAfterSendCmd(ret, tempState, nullptr, false);
    }
    return tempState;
}

void ServiceTreeItem::serviceUpdateStateAndSendLogBeforeSendCmd(ServiceObject *service)
{
    qInfo() << "send group cmd start";
}

void ServiceTreeItem::serviceUpdateStateAndSendLogAfterSendCmd(QByteArray &ret, int &state, ServiceObject *service, bool isCallingBySelf)
{
    qInfo() << "send group cmd end";
}
//! [7]

//! [8]
int ServiceTreeItem::row() const
{
    if (m_parentItem != nullptr)
        return m_parentItem->m_childItems.indexOf(const_cast<ServiceTreeItem*>(this));

    return 0;
}
//! [8]
int ServiceTreeItem::getServiceIndex(UdsServiceObject *service)
{
    for (int i = 0; i < m_childItems.size(); i++) {
        if (m_childItems.at(i)->itemData() == service) {
            return i;
        }
    }
    return -1;
}

const QList<ServiceTreeItem *> &ServiceTreeItem::childItems() const
{
    return m_childItems;
}
