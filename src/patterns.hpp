#pragma once
#include <vector>
#include <cmath>
#include <random>
#include <algorithm>

namespace deco {

constexpr float CELL = 30.f;
constexpr size_t MAX_OBJECTS = 8000;

struct Object {
    int id;
    float x, y;
    float scaleX = 1.f;
    float scaleY = 1.f;
    float rotation = 0.f;
};

enum class Style { Pattern, Frame, Scatter, Gradient, Columns, Wave };

struct Params {
    Style style = Style::Pattern;
    int x0 = 0, y0 = 0, x1 = 20, y1 = 8;
    std::vector<int> ids { 1 };
    int spacing = 1;
    float density = 0.25f;
    float amplitude = 3.f;
    float period = 8.f;
    unsigned seed = 42;
};

inline float toUnits(int cell) { return cell * CELL; }

class Generator {
public:
    explicit Generator(const Params& p) : p_(p), rng_(p.seed) {}

    std::vector<Object> run() {
        out_.clear();
        if (p_.ids.empty() || p_.x1 <= p_.x0 || p_.y1 <= p_.y0) return out_;
        const int step = std::max(1, p_.spacing + 1);

        switch (p_.style) {
            case Style::Pattern: {
                int k = 0;
                for (int y = p_.y0; y < p_.y1; y += step)
                    for (int x = p_.x0; x < p_.x1; x += step)
                        put(idAt(k++), x, y);
                break;
            }
            case Style::Frame: {
                int k = 0;
                for (int x = p_.x0; x < p_.x1; ++x) {
                    put(idAt(k++), x, p_.y0);
                    put(idAt(k++), x, p_.y1 - 1);
                }
                for (int y = p_.y0 + 1; y < p_.y1 - 1; ++y) {
                    put(idAt(k++), p_.x0, y);
                    put(idAt(k++), p_.x1 - 1, y);
                }
                break;
            }
            case Style::Scatter: {
                std::uniform_real_distribution<float> chance(0.f, 1.f);
                std::uniform_real_distribution<float> scale(0.6f, 1.f);
                std::uniform_int_distribution<int> pick(0, (int)p_.ids.size() - 1);
                std::uniform_int_distribution<int> turn(0, 3);
                for (int y = p_.y0; y < p_.y1; ++y)
                    for (int x = p_.x0; x < p_.x1; ++x)
                        if (chance(rng_) < p_.density) {
                            float s = scale(rng_);
                            put(p_.ids[pick(rng_)], x, y, s, s, 90.f * turn(rng_));
                        }
                break;
            }
            case Style::Gradient: {
                const int w = std::max(1, p_.x1 - p_.x0 - 1);
                int k = 0;
                for (int y = p_.y0; y < p_.y1; y += step)
                    for (int x = p_.x0; x < p_.x1; x += step) {
                        float t = float(x - p_.x0) / w;
                        float s = 1.f - 0.7f * t;
                        put(idAt(k++), x, y, s, s);
                    }
                break;
            }
            case Style::Columns: {
                int k = 0;
                for (int x = p_.x0; x < p_.x1; x += step, ++k)
                    for (int y = p_.y0; y < p_.y1; ++y)
                        put(idAt(k), x, y);
                break;
            }
            case Style::Wave: {
                const float mid = (p_.y0 + p_.y1) / 2.f;
                const float per = std::max(1.f, p_.period);
                int k = 0;
                for (int x = p_.x0; x < p_.x1; x += step) {
                    float y = mid + p_.amplitude * std::sin(2.f * 3.14159265f * (x - p_.x0) / per);
                    put(idAt(k++), x, (int)std::round(y));
                }
                break;
            }
        }
        return out_;
    }

private:
    Params p_;
    std::mt19937 rng_;
    std::vector<Object> out_;

    int idAt(int i) const { return p_.ids[i % p_.ids.size()]; }

    void put(int id, int cx, int cy, float sx = 1.f, float sy = 1.f, float rot = 0.f) {
        if (out_.size() >= MAX_OBJECTS) return;
        out_.push_back({ id, toUnits(cx), toUnits(cy), sx, sy, rot });
    }
};

inline std::vector<Object> generate(const Params& p) {
    return Generator(p).run();
}

} // namespace deco
