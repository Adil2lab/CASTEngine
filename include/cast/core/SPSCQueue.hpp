#pragma once

#include <atomic>
#include <cassert>
#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

namespace cast {

/**
 * @brief A lock-free Single Producer Single Consumer (SPSC) ring buffer.
 *
 * Uses std::atomic and acquire/release semantics to ensure high performance
 * and no thread contention for inter-unit communication.
 *
 * @tparam T The type of elements to store.
 */
template <typename T>
class SPSCQueue {
public:
    explicit SPSCQueue(size_t capacity)
        : m_capacity(capacity)
        , m_buffer(std::make_unique<T[]>(capacity + 1))
        , m_head(0)
        , m_tail(0)
    {
        assert(capacity > 0);
    }

    ~SPSCQueue() = default;

    // Non-copyable, non-movable for simplicity in this thread-safe context
    SPSCQueue(const SPSCQueue&) = delete;
    SPSCQueue& operator=(const SPSCQueue&) = delete;

    /**
     * @brief Push an item into the queue.
     * Only the Producer thread should call this.
     *
     * @param item The item to push.
     * @return true if successful, false if the queue is full.
     */
    bool push(const T& item) {
        const size_t head = m_head.load(std::memory_order_relaxed);
        const size_t next_head = (head + 1) % (m_capacity + 1);

        if (next_head == m_tail.load(std::memory_order_acquire)) {
            return false; // Queue is full
        }

        m_buffer[head] = item;
        m_head.store(next_head, std::memory_order_release);
        return true;
    }

    /**
     * @brief Pop an item from the queue.
     * Only the Consumer thread should call this.
     *
     * @return std::optional containing the item, or nullopt if the queue is empty.
     */
    std::optional<T> pop() {
        const size_t tail = m_tail.load(std::memory_order_relaxed);

        if (tail == m_head.load(std::memory_order_acquire)) {
            return std::nullopt; // Queue is empty
        }

        T item = m_buffer[tail];
        m_tail.store((tail + 1) % (m_capacity + 1), std::memory_order_release);
        return item;
    }

    /**
     * @brief Check if the queue is empty.
     */
    bool empty() const {
        return m_head.load(std::memory_order_acquire) == m_tail.load(std::memory_order_acquire);
    }

private:
    const size_t              m_capacity;
    const std::unique_ptr<T[]> m_buffer;

    alignas(64) std::atomic<size_t> m_head;
    alignas(64) std::atomic<size_t> m_tail;
};

} // namespace cast
