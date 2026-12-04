#include "rybinsk/peal.hpp"

#include <algorithm>
#include <utility>

namespace rybinsk {

Peal::Peal() = default;

Peal::Peal(int count) {
    if (count < 0) throw PealError("negative Peal size");
    if (count == 0) return;
    strokes_ = new Stroke[count]{};
    count_ = count;
}

Peal::Peal(const Stroke* strokes, int count) {
    if (count < 0 || (strokes == nullptr && count > 0)) {
        throw PealError("invalid Peal source");
    }
    if (count == 0) return;
    strokes_ = new Stroke[count];
    std::copy(strokes, strokes + count, strokes_);
    count_ = count;
}

Peal::Peal(const Peal& other) : Peal(other.strokes_, other.count_) {}

Peal::Peal(Peal&& other) noexcept : strokes_(other.strokes_), count_(other.count_) {
    other.strokes_ = nullptr;
    other.count_ = 0;
}

Peal::~Peal() { delete[] strokes_; }

Peal& Peal::operator=(const Peal& other) {
    if (this == &other) return *this;
    Peal temp(other);  // allocate/copy first, so the old value survives on failure
    std::swap(strokes_, temp.strokes_);
    std::swap(count_, temp.count_);
    return *this;
}

Peal& Peal::operator=(Peal&& other) noexcept {
    if (this == &other) return *this;
    delete[] strokes_;
    strokes_ = other.strokes_;
    count_ = other.count_;
    other.strokes_ = nullptr;
    other.count_ = 0;
    return *this;
}

int Peal::size() const { return count_; }

Stroke& Peal::operator[](int index) {
    if (index < 0 || index >= count_) throw PealError("Peal index out of range");
    return strokes_[index];
}

const Stroke& Peal::operator[](int index) const {
    if (index < 0 || index >= count_) throw PealError("Peal index out of range");
    return strokes_[index];
}

Peal Peal::operator+(const Peal& other) const {
    const int common = std::min(count_, other.count_);
    const int tail = std::max(count_, other.count_) - common;

    int resultCount = tail;
    for (int i = 0; i < common; ++i) {
        resultCount += (strokes_[i].bell == other.strokes_[i].bell) ? 1 : 2;
    }

    Peal result(resultCount);
    int out = 0;
    for (int i = 0; i < common; ++i) {
        const Stroke a = strokes_[i];
        const Stroke b = other.strokes_[i];
        if (a.bell == b.bell) {
            result[out++] = (a.beats >= b.beats) ? a : b;
        } else if (a.bell < b.bell) {
            result[out++] = a;
            result[out++] = b;
        } else {
            result[out++] = b;
            result[out++] = a;
        }
    }

    // Append the unmatched tail of the longer input, unchanged.
    if (count_ > other.count_) {
        for (int i = common; i < count_; ++i) result[out++] = strokes_[i];
    } else {
        for (int i = common; i < other.count_; ++i) result[out++] = other.strokes_[i];
    }
    return result;
}

Peal& Peal::operator+=(const Peal& other) {
    Peal combined = *this + other;  // safe when other aliases *this
    *this = std::move(combined);
    return *this;
}

bool Peal::operator==(const Peal& other) const {
    if (count_ != other.count_) return false;
    for (int i = 0; i < count_; ++i) {
        if (strokes_[i].bell != other.strokes_[i].bell ||
            strokes_[i].beats != other.strokes_[i].beats) return false;
    }
    return true;
}

bool Peal::operator!=(const Peal& other) const { return !(*this == other); }

Peal::operator int() const {
    int sum = 0;
    for (int i = 0; i < count_; ++i) sum += strokes_[i].beats;
    return sum;
}

}  // namespace rybinsk
