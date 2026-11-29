#include "rybinsk/peal.hpp"

namespace rybinsk {
namespace {


}  // namespace

Peal::Peal() {}

Peal::Peal(int count) {
    if (count < 0) {
        throw PealError("negative count");
    }
    if (count == 0) {
        return;
    }
    strokes_ = new Stroke[count]{};
    count_ = count;
}

Peal::Peal(const Stroke* strokes, int count) {
    if (count < 0) {
        throw PealError("negative count");
    }
    if (count > 0 && strokes == nullptr) {
        throw PealError("null strokes");
    }
    if (count == 0) {
        return;
    }
    strokes_ = new Stroke[count];
    count_ = count;
    for (int i = 0; i < count_; ++i) {
        strokes_[i] = strokes[i];
    }
}

Peal::Peal(const Peal& other) {
    if (other.count_ == 0) {
        return;
    }
    strokes_ = new Stroke[other.count_];
    count_ = other.count_;
    for (int i = 0; i < count_; ++i) {
        strokes_[i] = other.strokes_[i];
    }
}

Peal::Peal(Peal&& other) noexcept
    : strokes_(other.strokes_), count_(other.count_) {
    other.strokes_ = nullptr;
    other.count_ = 0;
}

Peal::~Peal() {
    delete[] strokes_;
}

Peal& Peal::operator=(const Peal& other) {
    if (this == &other) {
        return *this;
    }
    Stroke* next = nullptr;
    if (other.count_ > 0) {
        next = new Stroke[other.count_];
        for (int i = 0; i < other.count_; ++i) {
            next[i] = other.strokes_[i];
        }
    }
    delete[] strokes_;
    strokes_ = next;
    count_ = other.count_;
    return *this;
}

Peal& Peal::operator=(Peal&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    delete[] strokes_;
    strokes_ = other.strokes_;
    count_ = other.count_;
    other.strokes_ = nullptr;
    other.count_ = 0;
    return *this;
}

int Peal::size() const {
    return count_;
}

Stroke& Peal::operator[](int index) {
    if (index < 0 || index >= count_) {
        throw PealError("index out of range");
    }
    return strokes_[index];
}

const Stroke& Peal::operator[](int index) const {
    if (index < 0 || index >= count_) {
        throw PealError("index out of range");
    }
    return strokes_[index];
}

Peal Peal::operator+(const Peal& other) const {
    int common = count_;
    if (other.count_ < common) {
        common = other.count_;
    }

    int len = 0;
    for (int i = 0; i < common; ++i) {
        if (strokes_[i].bell == other.strokes_[i].bell) {
            len += 1;
        } else {
            len += 2;
        }
    }
    if (count_ > common) {
        len += count_ - common;
    } else if (other.count_ > common) {
        len += other.count_ - common;
    }

    Peal result(len);
    int pos = 0;
    for (int i = 0; i < common; ++i) {
        if (strokes_[i].bell == other.strokes_[i].bell) {
            if (other.strokes_[i].beats > strokes_[i].beats) {
                result.strokes_[pos++] = other.strokes_[i];
            } else {
                result.strokes_[pos++] = strokes_[i];
            }
        } else if (strokes_[i].bell < other.strokes_[i].bell) {
            result.strokes_[pos++] = strokes_[i];
            result.strokes_[pos++] = other.strokes_[i];
        } else {
            result.strokes_[pos++] = other.strokes_[i];
            result.strokes_[pos++] = strokes_[i];
        }
    }
    for (int i = common; i < count_; ++i) {
        result.strokes_[pos++] = strokes_[i];
    }
    for (int i = common; i < other.count_; ++i) {
        result.strokes_[pos++] = other.strokes_[i];
    }
    return result;
}

Peal& Peal::operator+=(const Peal& other) {
    *this = *this + other;
    return *this;
}

bool Peal::operator==(const Peal& other) const {
    if (count_ != other.count_) {
        return false;
    }
    for (int i = 0; i < count_; ++i) {
        if (strokes_[i].bell != other.strokes_[i].bell ||
            strokes_[i].beats != other.strokes_[i].beats) {
            return false;
        }
    }
    return true;
}

bool Peal::operator!=(const Peal& other) const {
    return !(*this == other);
}

Peal::operator int() const {
    if (count_ == 0) {
        return 0;
    }
    int sum = 0;
    for (int i = 0; i < count_; ++i) {
        sum += strokes_[i].beats;
    }
    return sum;
}

}  // namespace rybinsk
