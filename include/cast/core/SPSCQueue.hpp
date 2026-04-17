/**
 * @file SPSCQueue.hpp
 * @brief Lock-free Single Producer Single Consumer queue implementation.
 */

#pragma once

#include <atomic>
#include <cassert>
#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

namespace cast {

/**
 * @class SPSCQueue
 * @brief A lock-free Single Producer Single Consumer (SPSC) ring buffer.
 *
 * This queue is designed for high-performance inter-thread communication
 * where one thread produces data and another thread consumes it.
 * It uses std::atomic with acquire/release semantics to ensure visibility
 * and ordering without the overhead of mutexes.
 *
 * @tparam T The type of elements to store in the queue.
 */
template <typename T>
class SPSCQueue {
public:
    /**
     * @brief Constructs an SPSCQueue with a given capacity.
     * @param capacity The maximum number of elements the queue can hold.
     */
    explicit SPSCQueue(size_t capacity)
        : m_capacity(capacity)
        , m_buffer(std::make_unique<T[]>(capacity + 1))
        , m_head(0)
        , m_tail(0)
    {
        assert(capacity > 0);
    }

    /**
     * @brief Default destructor.
     */
    ~SPSCQueue() = default;

    // Non-copyable, non-movable for simplicity in this thread-safe context
    SPSCQueue(const SPSCQueue&) = delete;
    SPSCQueue& operator=(const SPSCQueue&) = delete;

    /**
     * @brief Push an item into the queue.
     * 
     * Only the Producer thread should call this method.
     *
     * @param item The item to push into the queue.
     * @return true if the item was successfully pushed, false if the queue is full.
     */
    bool push(const T& item) {
        // Relaxed load because only the producer thread modifies m_head.
        const size_t head = m_head.load(std::memory_order_relaxed);
        const size_t next_head = (head + 1) % (m_capacity + 1);

        // Acquire m_tail to ensure we see the latest updates from the consumer.
        if (next_head == m_tail.load(std::memory_order_acquire)) {
            return false; // Queue is full
        }

        m_buffer[head] = item;
        // Release the new head so the consumer thread sees the written data.
        m_head.store(next_head, std::memory_order_release);
        return true;
    }

    /**
     * @brief Pop an item from the queue.
     * 
     * Only the Consumer thread should call this method.
     *
     * @return std::optional containing the item if successful, or std::nullopt if empty.
     */
    std::optional<T> pop() {
        // Relaxed load because only the consumer thread modifies m_tail.
        const size_t tail = m_tail.load(std::memory_order_relaxed);

        // Acquire m_head to ensure we see the latest updates from the producer.
        if (tail == m_head.load(std::memory_order_acquire)) {
            return std::nullopt; // Queue is empty
        }

        T item = m_buffer[tail];
        // Release the new tail so the producer thread sees the space has been freed.
        m_tail.store((tail + 1) % (m_capacity + 1), std::memory_order_release);
        return item;
    }

    /**
     * @brief Check if the queue is empty.
     * @return true if the queue is empty, false otherwise.
     */
    bool empty() const {
        return m_head.load(std::memory_order_acquire) == m_tail.load(std::memory_order_acquire);
    }

private:
    /** @brief Capacity of the queue. */
    const size_t              m_capacity;
    /** @brief Internal buffer for storing elements. */
    const std::unique_ptr<T[]> m_buffer;

    /** @brief Atomic head index (producer index). Aligned to avoid false sharing. */
    alignas(64) std::atomic<size_t> m_head;
    /** @brief Atomic tail index (consumer index). Aligned to avoid false sharing. */
    alignas(64) std::atomic<size_t> m_tail;
};

} // namespace cast
