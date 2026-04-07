// Implementation of a minimal Python-like list supporting int or nested lists.
#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <vector>
#include <memory>
#include <cstddef>

class pylist {
    enum class Kind { INT, LIST };

    // When INT, only val_ is meaningful.
    // When LIST, vec_ holds the shared storage for elements.
    Kind kind_;
    long long val_{};
    std::shared_ptr<std::vector<pylist>> vec_;

    // Ensure this object is a list; if currently an int, convert to empty list.
    void ensure_list_() {
        if (kind_ != Kind::LIST) {
            kind_ = Kind::LIST;
            vec_ = std::make_shared<std::vector<pylist>>();
        }
    }

public:
    // Default constructs an empty list
    pylist() : kind_(Kind::LIST), vec_(std::make_shared<std::vector<pylist>>()) {}

    // Construct from integer
    pylist(int v) : kind_(Kind::INT), val_(v) {}
    pylist(long long v) : kind_(Kind::INT), val_(v) {}

    // Copy/move defaulted: shared_ptr ensures reference semantics for lists
    pylist(const pylist&) = default;
    pylist(pylist&&) noexcept = default;
    pylist& operator=(const pylist&) = default;
    pylist& operator=(pylist&&) noexcept = default;

    // Assign an integer to this pylist (replacing current value)
    pylist& operator=(long long v) {
        kind_ = Kind::INT;
        val_ = v;
        vec_.reset();
        return *this;
    }
    pylist& operator=(int v) { return (*this = static_cast<long long>(v)); }

    // Append an element (int or pylist) to the list (O(1) amortized)
    void append(const pylist& x) {
        ensure_list_();
        vec_->push_back(x);
    }
    void append(int v) { append(pylist(v)); }
    void append(long long v) { append(pylist(v)); }

    // Pop from the end; if not a list or empty, return an empty list
    pylist pop() {
        if (kind_ != Kind::LIST || !vec_ || vec_->empty()) {
            return pylist();
        }
        pylist tmp = vec_->back();
        vec_->pop_back();
        return tmp;
    }

    // Subscript access (O(1)). Assumes this is a list.
    pylist& operator[](std::size_t i) {
        ensure_list_();
        return (*vec_)[i];
    }
    const pylist& operator[](std::size_t i) const {
        // For const access, still assume list semantics
        return (*vec_)[i];
    }

    // Implicit conversion to integer for arithmetic/bitwise/compare contexts.
    // Only meaningful when this object holds an int. If it is a list, returns 0.
    // The testcases only apply arithmetic to int elements as guaranteed.
    operator long long() const {
        if (kind_ == Kind::INT) return val_;
        // For safety in undefined contexts, return 0 for non-int; tests avoid this.
        return 0;
    }

    // Stream output: prints ints directly; lists as [a, b, [c]] recursively.
    friend std::ostream& operator<<(std::ostream& os, const pylist& ls) {
        if (ls.kind_ == Kind::INT) {
            os << ls.val_;
            return os;
        }
        os << '[';
        if (ls.vec_) {
            for (std::size_t i = 0; i < ls.vec_->size(); ++i) {
                if (i) os << ", ";
                os << (*ls.vec_)[i];
            }
        }
        os << ']';
        return os;
    }
};

#endif // PYLIST_H

