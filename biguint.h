#pragma once

#include <cstdint>
#include <array>
#include "orderedpair.h"


// splits a biguint in half
template <uint64_t size>
OrderedPair<std::array<uint64_t, size / 2>> split(const std::array<uint64_t, size>& num) {
    std::array<uint64_t, size / 2> low{};
    std::array<uint64_t, size / 2> high{};
    for(int i = 0;i < size / 2;i++) {
        low[i] = num[i];
        high[i] = num[i + size / 2];
    }
    return OrderedPair<std::array<uint64_t, size / 2>>{low, high};
}

// splits a biguint with 2 parts into the low part and the high part
OrderedPair<uint64_t> split(const std::array<uint64_t, 2>& num) {
    return OrderedPair<uint64_t>{num[0], num[1]};
}

// splits a 64-bit uint into two 32-bit uints
OrderedPair<uint32_t> split(const uint64_t& num) {
    return OrderedPair<uint32_t>{uint32_t(num & 0x00000000FFFFFFFFUL), uint32_t((num & 0xFFFFFFFF00000000UL) >> 32)};
}



// pairless versions (low and high are separate functions)

template <uint64_t size>
std::array<uint64_t, size / 2> lowHalf(const std::array<uint64_t, size>& num) {
    std::array<uint64_t, size / 2> low{};
    for(int i = 0;i < size / 2;i++) {
        low[i] = num[i];
    }
    return low;
}

template <uint64_t size>
std::array<uint64_t, size / 2> highHalf(const std::array<uint64_t, size>& num) {
    std::array<uint64_t, size / 2> high{};
    for(int i = 0;i < size / 2;i++) {
        high[i] = num[i + size / 2];
    }
    return high;
}

uint64_t lowHalf(const std::array<uint64_t, 2>& num) {
    return num[0];
}

uint64_t highHalf(const std::array<uint64_t, 2>& num) {
    return num[1];
}

uint32_t lowHalf(const uint64_t& num) {
    return num & 0x00000000FFFFFFFFUL;
}

uint32_t highHalf(const uint64_t& num) {
    return (num & 0xFFFFFFFF00000000UL) >> 32;
}



// concatenates two biguints into a single biguint with double the size
template <uint64_t size>
std::array<uint64_t, size * 2> concat(const OrderedPair<std::array<uint64_t, size>>& nums) {
    std::array<uint64_t, size * 2> newNum{};
    for(int i = 0;i < size;i++) {
        newNum[i] = nums.low[i];
        newNum[i + size] = nums.high[i];
    }
    return newNum;
}

// concatenates two 64-bit uints into a single 128-bit biguint
std::array<uint64_t, 2> concat(const OrderedPair<uint64_t>& nums) {
    return std::array<uint64_t, 2>{nums.low, nums.high};
}


// concatenates two 32-bit uints into a single 64-bit uint
uint64_t concat(const OrderedPair<uint32_t>& nums) {
    return uint64_t(nums.low) + (uint64_t(nums.high) << 32);
}



// pairless

template <uint64_t size>
std::array<uint64_t, size * 2> concat(const std::array<uint64_t, size>& low, const std::array<uint64_t, size>& high) {
    std::array<uint64_t, size * 2> combined{};
    for(int i = 0;i < size;i++) {
        combined[i] = low[i];
        combined[i + size] = high[i];
    }
    return combined;
}

std::array<uint64_t, 2> concat(const uint64_t& low, const uint64_t& high) {
    return std::array<uint64_t, 2>{low, high};
}

uint64_t concat(const uint32_t& low, const uint32_t& high) {
    return uint64_t(low) + (uint64_t(high) << 32);
}
