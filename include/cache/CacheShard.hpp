# Per - code shard definition for cache engines.

#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// CacheShard.hpp  —  One shard pinned to one CPU core
// Phase 1: stub only. Logic added in Phase 5.
// ─────────────────────────────────────────────────────────────────────────────
#include <chrono>
#include <mutex>
#include <optional>
#include <string>

#include "CacheStats.hpp"

namespace cache {

class CacheShard {
public:
    explicit CacheShard(std::size_t capacity);
    ~CacheShard();

    std::optional<std::string> get(const std::string& key);
    void put(const std::string& key,
             const std::string& value,
             std::chrono::milliseconds ttl);
    bool remove(const std::string& key);

    CacheStats stats() const;

private:
    std::size_t       capacity_;
    mutable std::mutex mtx_;

    // TODO Phase 3: LRUCache    lru_;
    // TODO Phase 2: MemoryPool  pool_;
    // TODO Phase 5: CacheStats  stats_;
};

} // namespace cache