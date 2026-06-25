# Cache statistics implementation for cache engines.
#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// CacheStats.hpp  —  Lock-free per-shard counters
// Phase 1: stub only. Logic added in Phase 8.
// ─────────────────────────────────────────────────────────────────────────────
#include <atomic>
#include <cstdint>

namespace cache {

struct CacheStats {
    std::atomic<uint64_t> hits      {0};
    std::atomic<uint64_t> misses    {0};
    std::atomic<uint64_t> evictions {0};
    std::atomic<uint64_t> expired   {0};
    std::atomic<uint64_t> puts      {0};
    std::atomic<uint64_t> removes   {0};

    // Aggregate another stats object into this one
    void merge(const CacheStats& other);

    // Reset all counters
    void reset();

    // Non-copyable because of atomics; use merge() instead
    CacheStats() = default;
    CacheStats(const CacheStats&)            = delete;
    CacheStats& operator=(const CacheStats&) = delete;
};

} // namespace cache