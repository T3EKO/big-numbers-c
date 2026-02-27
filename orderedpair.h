#pragma once

// stores high and low of same type
template <typename T>
struct OrderedPair {
    T low;
    T high;

    OrderedPair();
    OrderedPair(T low, T high);
};

template <typename T>
OrderedPair<T>::OrderedPair() : low{}, high{} { }

template <typename T>
OrderedPair<T>::OrderedPair(T low, T high) : low{low}, high{high} { }
