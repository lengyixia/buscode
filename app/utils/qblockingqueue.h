#ifndef QBLOCKINGQUEUE_H
#define QBLOCKINGQUEUE_H

#include <QMutexLocker>
#include <QWaitCondition>
#include <QQueue>

template<typename T>
class BlockingQueue
{
public:
    BlockingQueue()
        : m_mutex()
        , m_notEmpty()
        , m_queue()
    {
    }

    void put(const T& x)
    {
        QMutexLocker lock(&m_mutex);
        m_queue.enqueue(x);
        m_notEmpty.notify_one(); // wait morphing saves us
        // http://www.domaigne.com/blog/computing/condvars-signal-with-mutex-locked-or-not/
    }

    void put(T&& x)
    {
        QMutexLocker lock(&m_mutex);
        m_queue.enqueue(std::move(x));
        m_notEmpty.notify_one();
    }

    T take()
    {
        QMutexLocker lock(&m_mutex);
        // always use a while-loop, due to spurious wakeup
        while (m_queue.isEmpty()) {
            m_notEmpty.wait(&m_mutex);
        }

        Q_ASSERT(!m_queue.isEmpty());
        return m_queue.dequeue();
    }

    T get()
    {
        return take();
    }

    size_t size() const
    {
        QMutexLocker lock(&m_mutex);
        return m_queue.size();
    }

private:
    mutable QMutex m_mutex;
    QWaitCondition m_notEmpty ;
    QQueue<T> m_queue;
};

#endif // QBLOCKINGQUEUE_H
