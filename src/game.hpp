#pragma once
#include <random>
#include <string>
#include <string_view>
#include <optional>
#include <cstdint>

namespace ora {
struct Time { int hour, minute; };
inline bool operator==(Time a, Time b) { return a.hour == b.hour && a.minute == b.minute; }
enum class Answer { Invalid, Correct, Incorrect, AlreadyAnswered };
inline std::optional<int> parse(std::wstring_view s, int low, int high) {
    if (s.empty() || s.size() > 2) return {};
    int n = 0;
    for (wchar_t c : s) {
        if (c < L'0' || c > L'9') return {};
        n = n * 10 + (c - L'0');
    }
    if (n < low || n > high) return {};
    return n;
}
inline double minute_angle(Time t) { return t.minute * 6.0; }
inline double hour_angle(Time t) { return (t.hour % 12) * 30.0 + t.minute * 0.5; }
inline std::wstring format(Time t) {
    return std::to_wstring(t.hour) + L":" + (t.minute < 10 ? L"0" : L"") + std::to_wstring(t.minute);
}
class Game {
    std::mt19937 rng_;
    Time question_{12, 0};
    bool answered_ = false, first_ = true;
    std::uint64_t total_ = 0, correct_ = 0;
public:
    explicit Game(std::uint32_t seed = std::random_device{}()) : rng_(seed) { next(); }
    Time question() const { return question_; }
    bool answered() const { return answered_; }
    std::uint64_t total() const { return total_; }
    std::uint64_t correct() const { return correct_; }
    void next() {
        std::uniform_int_distribution<int> pick(0, 719);
        Time t;
        do {
            const int v = pick(rng_);
            t = {v / 60 + 1, v % 60};
        } while (!first_ && t == question_);
        question_ = t;
        first_ = false;
        answered_ = false;
    }
    Answer check(std::wstring_view hour, std::wstring_view minute) {
        if (answered_) return Answer::AlreadyAnswered;
        const auto h = parse(hour, 1, 12);
        const auto m = parse(minute, 0, 59);
        if (!h || !m) return Answer::Invalid;
        answered_ = true;
        ++total_;
        if (Time{*h, *m} == question_) { ++correct_; return Answer::Correct; }
        return Answer::Incorrect;
    }
};
}
