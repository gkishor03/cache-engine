# TTL expiration policy implementation for cache engines.
#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// TTLManager.hpp  —  TTL expiration (lazy + active sweep)
// Phase 1: stub only. Logic added in Phase 4.
// ─────────────────────────────────────────────────────────────────────────────
#include <atomic>
#include <chrono>
#include <functional>
#include <thread>

namespace cache {

class TTLManager {
public:
    using ExpireCallback = std::function<void(const std::string& key)>;

    // sweep_interval: how often the background thread scans for expired keys
    explicit TTLManager(std::chrono::milliseconds sweep_interval
                        = std::chrono::seconds(1));
    ~TTLManager();

    // Start background sweep thread
    void start(ExpireCallback on_expire);
    void stop();

    // Called on every GET for lazy expiration check
    static bool is_expired(std::chrono::steady_clock::time_point expiry);

    // Compute absolute expiry from a relative TTL
    static std::chrono::steady_clock::time_point make_expiry(
        std::chrono::milliseconds ttl);

private:
    void sweep_loop();

    std::chrono::milliseconds sweep_interval_;
    std::atomic<bool>         running_{false};
    std::thread               sweep_thread_;
    ExpireCallback            on_expire_;
};

} // namespace cache