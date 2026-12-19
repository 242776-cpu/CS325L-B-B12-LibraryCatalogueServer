#ifndef MODULE3_SEARCH_CACHE_H
#define MODULE3_SEARCH_CACHE_H

#include <cstddef>
#include <list>
#include <mutex>
#include <optional>
#include <iterator>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace library::search {

enum class CachePolicy { Lru, Fifo };

struct CacheStats {
    std::size_t hits = 0;
    std::size_t misses = 0;
    std::size_t evictions = 0;
};

// A bounded, mutex-protected cache. The list front is the oldest item;
// LRU moves a hit to the back, while FIFO preserves insertion order.
template <typename Key, typename Value>
class BasicSearchCache {
public:
    explicit BasicSearchCache(std::size_t capacity, CachePolicy policy)
        : capacity_(capacity), policy_(policy)
    {
        if (capacity_ == 0) throw std::invalid_argument("cache capacity must be at least one");
    }

    std::optional<Value> get(const Key& key)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto found = entries_.find(key);
        if (found == entries_.end()) { ++stats_.misses; return std::nullopt; }
        ++stats_.hits;
        if (policy_ == CachePolicy::Lru) {
            order_.splice(order_.end(), order_, found->second.position);
            found->second.position = std::prev(order_.end());
        }
        return found->second.value;
    }

    void put(const Key& key, const Value& value)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto found = entries_.find(key);
        if (found != entries_.end()) {
            found->second.value = value;
            if (policy_ == CachePolicy::Lru) {
                order_.splice(order_.end(), order_, found->second.position);
                found->second.position = std::prev(order_.end());
            }
            return;
        }
        if (entries_.size() == capacity_) {
            const Key oldest = order_.front();
            entries_.erase(oldest);
            order_.pop_front();
            ++stats_.evictions;
        }
        order_.push_back(key);
        entries_.emplace(key, Node{value, std::prev(order_.end())});
    }

    void clear()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        entries_.clear(); order_.clear(); stats_ = {};
    }

    // A locked snapshot lets the teaching view show the next eviction.
    std::list<Key> orderSnapshot() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return order_;
    }

    CacheStats stats() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return stats_;
    }

    std::size_t size() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return entries_.size();
    }

private:
    struct Node { Value value; typename std::list<Key>::iterator position; };
    std::size_t capacity_;
    CachePolicy policy_;
    mutable std::mutex mutex_;
    std::list<Key> order_;
    std::unordered_map<Key, Node> entries_;
    CacheStats stats_;
};

} // namespace library::search

#endif
