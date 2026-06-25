# LRU eviction policy implementation for cache engines.

#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// LRUCache.hpp  —  O(1) LRU via HashMap + Doubly Linked List
// Phase 1: stub only. Logic added in Phase 3.
// ─────────────────────────────────────────────────────────────────────────────
#include <list>
#include <optional>
#include <string>
#include <unordered_map>

namespace cache {

class LRUCache {
public:
    using Key   = std::string;
    using Value = std::string;

    explicit LRUCache(std::size_t capacity);
    ~LRUCache() = default;

    // Returns value if key exists and is not expired. Promotes to MRU position.
    std::optional<Value> get(const Key& key);

    // Insert or update. Evicts LRU entry when over capacity.
    void put(const Key& key, Value value);

    // Returns true if key was present and removed.
    bool remove(const Key& key);

    std::size_t size()     const;
    std::size_t capacity() const;

private:
    using ListIt = std::list<std::pair<Key, Value>>::iterator;

    std::size_t                          capacity_;
    std::list<std::pair<Key, Value>>     order_;   // front = MRU, back = LRU
    std::unordered_map<Key, ListIt>      index_;   // O(1) lookup
};

} // namespace cache