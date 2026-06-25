# Main engine interface for cache engines.
#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// CacheEngine.hpp  —  Top-level public API
// Phase 1: stub only. Logic added in Phase 7.
// ─────────────────────────────────────────────────────────────────────────────
#include <chrono>
#include <optional>
#include <string>

#include "CacheStats.hpp"

namespace cache {

    class CacheEngine {
        public:
            // num_shards  : how many per-core shards to create
            // shard_cap   : max entries per shard before LRU eviction
            explicit CacheEngine(std::size_t num_shards  = 0,   // 0 = auto-detect cores
                                std::size_t shard_cap   = 1024);
            ~CacheEngine();

            // Core operations
            std::optional<std::string> get(const std::string& key);
            void put(const std::string& key,
                    const std::string& value,
                    std::chrono::milliseconds ttl = std::chrono::milliseconds::zero());
            bool remove(const std::string& key);

            // Aggregate stats across all shards
            CacheStats stats() const;

            // Non-copyable / non-movable (owns threads)
            CacheEngine(const CacheEngine&)            = delete;
            CacheEngine& operator=(const CacheEngine&) = delete;
    };

} // namespace cache