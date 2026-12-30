#ifndef _THREAD_SAFE_QUEUE_HPP_
#define _THREAD_SAFE_QUEUE_HPP_

#include <mutex>
#include <utility>
#include <vector>

namespace utils
{

    template <typename T>
    class ThreadSafeQueue
    {
    public:
        void Push(T element)
        {
            std::lock_guard lock(m_mutex);
            m_elements.push_back(std::move(element));
        }

        std::vector<T> Drain()
        {
            std::lock_guard lock(m_mutex);
            return std::exchange(m_elements, {});
        }

    private:
        std::mutex m_mutex;
        std::vector<T> m_elements;
    };

}

#endif // _THREAD_SAFE_QUEUE_HPP_
