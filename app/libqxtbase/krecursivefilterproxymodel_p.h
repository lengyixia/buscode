#ifndef KRECURSIVEFILTERPROXYMODEL_P_H
#define KRECURSIVEFILTERPROXYMODEL_P_H

#include "krecursivefilterproxymodel.h"
#include <QMetaMethod>

namespace Utils {

inline static bool passRolesToDataChanged()
{
    // runtime check to ensure a KF5 built against Qt < 5.5 keeps working when Qt is updated to 5.5 and above but KF5 is not rebuild
    // TODO: remove once Qt 5.5 or above is required for frameworks
    static const bool passRoles = QT_VERSION >= 0x050500 // no runtime check required when we built against Qt 5.5 or higher
        || KRecursiveFilterProxyModel::staticMetaObject.indexOfMethod("_q_sourceDataChanged(QModelIndex,QModelIndex,QVector<int>)") != -1;
    return passRoles;
}

class KRecursiveFilterProxyModelPrivate
{
    Q_DECLARE_PUBLIC(KRecursiveFilterProxyModel)

public:
    KRecursiveFilterProxyModelPrivate(KRecursiveFilterProxyModel *model)
        : completeInsert(false)
        , q_ptr(model)
    {
        qRegisterMetaType<QModelIndex>("QModelIndex");
    }

    inline QMetaMethod findMethod(const char *signature) const
    {
        Q_Q(const KRecursiveFilterProxyModel);
        const int idx = q->metaObject()->indexOfMethod(signature);
        Q_ASSERT(idx != -1);
        return q->metaObject()->method(idx);
    }

    // Convenience methods for invoking the QSFPM Q_SLOTS. Those slots must be invoked with invokeMethod
    // because they are Q_PRIVATE_SLOTs
    inline void invokeDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int> &roles = QVector<int>())
    {
        Q_Q(KRecursiveFilterProxyModel);
        bool success = false;
        if (passRolesToDataChanged()) {
            // required for Qt 5.5 and upwards, see commit f96baeb75fc in qtbase
            static const QMetaMethod m = findMethod("_q_sourceDataChanged(QModelIndex,QModelIndex,QVector<int>)");
            success = m.invoke(q, Qt::DirectConnection,
                    Q_ARG(QModelIndex, topLeft),
                    Q_ARG(QModelIndex, bottomRight),
                    Q_ARG(QVector<int>, roles));
        } else {
            // backwards compatibility
            static const QMetaMethod m = findMethod("_q_sourceDataChanged(QModelIndex,QModelIndex)");
            success = m.invoke(q, Qt::DirectConnection,
                    Q_ARG(QModelIndex, topLeft),
                    Q_ARG(QModelIndex, bottomRight));
        }
        Q_UNUSED(success);
        Q_ASSERT(success);
    }

    inline void invokeRowsInserted(const QModelIndex &source_parent, int start, int end)
    {
        Q_Q(KRecursiveFilterProxyModel);
        static const QMetaMethod m = findMethod("_q_sourceRowsInserted(QModelIndex,int,int)");
        bool success = m.invoke(q, Qt::DirectConnection,
                Q_ARG(QModelIndex, source_parent),
                Q_ARG(int, start),
                Q_ARG(int, end));
        Q_UNUSED(success);
        Q_ASSERT(success);
    }

    inline void invokeRowsAboutToBeInserted(const QModelIndex &source_parent, int start, int end)
    {
        Q_Q(KRecursiveFilterProxyModel);
        static const QMetaMethod m = findMethod("_q_sourceRowsAboutToBeInserted(QModelIndex,int,int)");
        bool success = m.invoke(q, Qt::DirectConnection,
                Q_ARG(QModelIndex, source_parent),
                Q_ARG(int, start),
                Q_ARG(int, end));
        Q_UNUSED(success);
        Q_ASSERT(success);
    }

    inline void invokeRowsRemoved(const QModelIndex &source_parent, int start, int end)
    {
        Q_Q(KRecursiveFilterProxyModel);
        static const QMetaMethod m = findMethod("_q_sourceRowsRemoved(QModelIndex,int,int)");
        bool success = m.invoke(q, Qt::DirectConnection,
                Q_ARG(QModelIndex, source_parent),
                Q_ARG(int, start),
                Q_ARG(int, end));
        Q_UNUSED(success);
        Q_ASSERT(success);
    }

    inline void invokeRowsAboutToBeRemoved(const QModelIndex &source_parent, int start, int end)
    {
        Q_Q(KRecursiveFilterProxyModel);
        static const QMetaMethod m = findMethod("_q_sourceRowsAboutToBeRemoved(QModelIndex,int,int)");
        bool success = m.invoke(q, Qt::DirectConnection,
                Q_ARG(QModelIndex, source_parent),
                Q_ARG(int, start),
                Q_ARG(int, end));
        Q_UNUSED(success);
        Q_ASSERT(success);
    }

    /**
        Force QSortFilterProxyModel to re-evaluate whether to hide or show index and its parents.
        */
    void refreshAscendantMapping(const QModelIndex &index);

    QModelIndex lastFilteredOutAscendant(const QModelIndex &index);

    bool completeInsert;
    QModelIndex lastHiddenAscendantForInsert;

public:
    void sourceDataChanged(const QModelIndex &source_top_left, const QModelIndex &source_bottom_right, const QVector<int> &roles = QVector<int>());
    void sourceRowsAboutToBeInserted(const QModelIndex &source_parent, int start, int end);
    void sourceRowsInserted(const QModelIndex &source_parent, int start, int end);
    void sourceRowsAboutToBeRemoved(const QModelIndex &source_parent, int start, int end);
    void sourceRowsRemoved(const QModelIndex &source_parent, int start, int end);

private:
    KRecursiveFilterProxyModel *q_ptr;
};

}

#endif // KRECURSIVEFILTERPROXYMODEL_P_H
