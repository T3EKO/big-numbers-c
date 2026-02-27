#pragma once

#include <cstdint>

#include "orderedpair.h"
#include "biguint.h"

#define MAXUINT64 0xFFFFFFFFFFFFFFFFUL

// computes the full 128-bit sum of two 64-bit uints and returns it as an ordered pair (carry will only ever be <= 1 bit, but is returned as uint64 for convinience)
OrderedPair<uint64_t> _fullSum(const uint64_t& a, const uint64_t& b) {
    uint64_t low = a + b;
    uint64_t carry = uint64_t{MAXUINT64 - a < b};
    return OrderedPair<uint64_t>{low, carry};
}

// computes the full 128-bit sum of three 64-biit uints and returns it as an ordered pair (carry will only ever be <= 2 bits, but is returned as uint64 for convinience)
OrderedPair<uint64_t> _fullSum(const uint64_t& a, const uint64_t& b, const uint64_t& c) {
    OrderedPair<uint64_t> sumab = _fullSum(a, b);
    OrderedPair<uint64_t> sumablowc = _fullSum(sumab.low, c);
    uint64_t highSum = sumab.high + sumablowc.high;
    return OrderedPair<uint64_t>{sumablowc.low, highSum};
}

// computes the full 256-bit sum of two 128-bit uints and returns it as an ordered pair
// OrderedPair<std::array<uint64_t, 2>> fullSum(const std::array<uint64_t, 2>& a, const std::array<uint64_t, 2>& b) {
//     OrderedPair<uint64_t> apair = split(a);
//     OrderedPair<uint64_t> bpair = split(b);
//     OrderedPair<uint64_t> lowSum = fullSum(apair.low, bpair.low);
//     OrderedPair<uint64_t> highSum = fullSum(lowSum.high, apair.high, bpair.high);

// }

// computes the full 128-bit product of two 64-bit uints and returns them as the low and high parts of an ordered pair
OrderedPair<uint64_t> _fullProduct(const uint64_t& a, const uint64_t& b) {
    // split inputs into high and low parts
    OrderedPair<uint32_t> apair = split(a);
    OrderedPair<uint32_t> bpair = split(b);
    // compute the product of low * low
    uint64_t ab = uint64_t(apair.low) * uint64_t(bpair.low);    // -- __ __ xx XX
    // compute the product of high * high
    uint64_t AB = uint64_t(apair.high) * uint64_t(bpair.high);  // -- xx XX __ __

    // compute the middle products of low * high & high * low
    uint64_t Ab = uint64_t(apair.high) * uint64_t(bpair.low);   // -- __ xx XX __
    uint64_t aB = uint64_t(apair.low) * uint64_t(bpair.high);   // -- __ xx XX __

    // find the full 128-bit sum of the middle products (can be bigger than 2^64 - 1 so we need a carry -> high part of sum)
    OrderedPair<uint64_t> sumAbaB = _fullSum(Ab, aB);            // cc CC XX XX __

    // split the low product into high and low parts
    OrderedPair<uint32_t> abpair = split(ab);
    // store the low part of the low product in the 1s place of the result
    uint32_t prod0 = abpair.low;

    // split the low part of the middle term into high and low parts
    OrderedPair<uint32_t> sumAbaBlowpair = split(sumAbaB.low);
    // compute the sum for the 2^32s place of the result (summing the high part of the low term and the low part of the middle term)
    uint64_t sum1 = uint64_t(abpair.high) + uint64_t(sumAbaBlowpair.low);
    // split the computed sum into high and low parts
    OrderedPair<uint32_t> sum1pair = split(sum1);
    // store the low part of the sum in the 2^32s place of the result
    uint32_t prod1 = sum1pair.low;

    // split the high product into high and low parts
    OrderedPair<uint32_t> ABpair = split(AB);
    // compute the sum for the 2^64s place of the result (summing the high part of the middle term, the carry from sum1, and the low part of the high term)
    uint64_t sum2 = uint64_t(sumAbaBlowpair.high) + uint64_t(sum1pair.high) + uint64_t(ABpair.low);
    // split the computed sum into high and low parts
    OrderedPair<uint32_t> sum2pair = split(sum2);
    // store the low part of the sum in the 2^64s place of the result
    uint32_t prod2 = sum2pair.low;

    // split the high part of the middle term into high and low parts
    OrderedPair<uint32_t> sumAbaBhighpair = split(sumAbaB.high);
    // compute the sum for the 2^96s place of the result (summing the high part of the high term, the low part of the carry from the middle term, and the carry from sum2)
    uint64_t sum3 = uint64_t(ABpair.high) + uint64_t(sumAbaBhighpair.low) + uint64_t(sum2pair.high);
    // split the computed sum into high and low parts (the high part should be 0)
    OrderedPair<uint32_t> sum3pair = split(sum3);
    // store the low part of the sum in the 2^96s place of the result
    uint32_t prod3 = sum3pair.low;

    // join together the high and low parts of the result
    OrderedPair<uint32_t> lowPair{prod0, prod1};
    OrderedPair<uint32_t> highPair{prod2, prod3};
    uint64_t low = concat(lowPair);
    uint64_t high = concat(highPair);

    return {low, high};
}










// pairless versions (hopefully will be less convoluted/cluttered EDIT: it worked!!! :3)

std::array<uint64_t, 2> fullSum(const uint64_t& a, const uint64_t& b) {
    uint64_t low = a + b;
    uint64_t high = uint64_t{MAXUINT64 - a < b};
    return {low, high};
}

std::array<uint64_t, 2> fullSum(const uint64_t& a, const uint64_t& b, const uint64_t& c) {
    std::array<uint64_t, 2> sum_ab = fullSum(a, b);
    std::array<uint64_t, 2> sum_all_low = fullSum(sum_ab[0], c);
    uint64_t sum_all_high = sum_ab[1] + sum_all_low[1];
    return {sum_all_low[0], sum_all_high};
}

template <uint64_t size = 2>
std::array<uint64_t, 4> fullSum(const std::array<uint64_t, 2>& a, const std::array<uint64_t, 2>& b) {
    std::array<uint64_t, 2> lowSum = fullSum(lowHalf(a), lowHalf(b));
    std::array<uint64_t, 2> highSum = fullSum(highHalf(lowSum), highHalf(a), highHalf(b));
    return concat(concat(lowHalf(lowSum), lowHalf(highSum)), concat(highHalf(highSum), {}));
}

template <uint64_t size = 2>
std::array<uint64_t, 4> fullSum(const std::array<uint64_t, 2>& a, const std::array<uint64_t, 2>& b, const std::array<uint64_t, 2>& c) {
    std::array<uint64_t, 4> sum_ab = fullSum(a, b);
    std::array<uint64_t, 4> sum_all_low = fullSum(lowHalf(sum_ab), c);
    std::array<uint64_t, 4> sum_all_high = fullSum(highHalf(sum_ab), highHalf(sum_all_low));
    return concat(lowHalf(sum_all_low), lowHalf(sum_all_high));
}

// std::array<uint64_t, 8> fullSum(const std::array<uint64_t, 4>& a, const std::array<uint64_t, 4>& b) {
//     std::array<uint64_t, 4> lowSum = fullSum(lowHalf(a), lowHalf(b));
//     std::array<uint64_t, 4> highSum = fullSum(highHalf(lowSum), highHalf(a), highHalf(b));
//     return concat(concat(lowHalf(lowSum), lowHalf(highSum)), concat(highHalf(highSum), {}));
// }

// std::array<uint64_t, 8> fullSum(const std::array<uint64_t, 4>& a, const std::array<uint64_t, 4>& b, const std::array<uint64_t, 4>& c) {
//     std::array<uint64_t, 8> sum_ab = fullSum(a, b);
//     std::array<uint64_t, 8> sum_all_low = fullSum(lowHalf(sum_ab), c);
//     std::array<uint64_t, 8> sum_all_high = fullSum(highHalf(sum_ab), highHalf(sum_all_low));
//     return concat(lowHalf(sum_all_low), lowHalf(sum_all_high));
// }

// std::array<uint64_t, 16> fullSum(const std::array<uint64_t, 8>& a, const std::array<uint64_t, 8>& b) {
//     std::array<uint64_t, 8> lowSum = fullSum(lowHalf(a), lowHalf(b));
//     std::array<uint64_t, 8> highSum = fullSum(highHalf(lowSum), highHalf(a), highHalf(b));
//     return concat(concat(lowHalf(lowSum), lowHalf(highSum)), concat(highHalf(highSum), {}));
// }

// std::array<uint64_t, 16> fullSum(const std::array<uint64_t, 8>& a, const std::array<uint64_t, 8>& b, const std::array<uint64_t, 8>& c) {
//     std::array<uint64_t, 16> sum_ab = fullSum(a, b);
//     std::array<uint64_t, 16> sum_all_low = fullSum(lowHalf(sum_ab), c);
//     std::array<uint64_t, 16> sum_all_high = fullSum(highHalf(sum_ab), highHalf(sum_all_low));
//     return concat(lowHalf(sum_all_low), lowHalf(sum_all_high));
// }

// std::array<uint64_t, 32> fullSum(const std::array<uint64_t, 16>& a, const std::array<uint64_t, 16>& b) {
//     std::array<uint64_t, 16> lowSum = fullSum(lowHalf(a), lowHalf(b));
//     std::array<uint64_t, 16> highSum = fullSum(highHalf(lowSum), highHalf(a), highHalf(b));
//     return concat(concat(lowHalf(lowSum), lowHalf(highSum)), concat(highHalf(highSum), {}));
// }

// std::array<uint64_t, 32> fullSum(const std::array<uint64_t, 16>& a, const std::array<uint64_t, 16>& b, const std::array<uint64_t, 16>& c) {
//     std::array<uint64_t, 32> sum_ab = fullSum(a, b);
//     std::array<uint64_t, 32> sum_all_low = fullSum(lowHalf(sum_ab), c);
//     std::array<uint64_t, 32> sum_all_high = fullSum(highHalf(sum_ab), highHalf(sum_all_low));
//     return concat(lowHalf(sum_all_low), lowHalf(sum_all_high));
// }

template <uint64_t size>
std::array<uint64_t, size * 2> fullSum(const std::array<uint64_t, size>& a, const std::array<uint64_t, size>& b) {
    std::array<uint64_t, size> lowSum = fullSum<size / 2>(lowHalf(a), lowHalf(b));
    std::array<uint64_t, size> highSum = fullSum<size / 2>(highHalf(lowSum), highHalf(a), highHalf(b));
    return concat(concat(lowHalf(lowSum), lowHalf(highSum)), concat(highHalf(highSum), {}));
}

template <uint64_t size>
std::array<uint64_t, size * 2> fullSum(const std::array<uint64_t, size>& a, const std::array<uint64_t, size>& b, const std::array<uint64_t, size>& c) {
    std::array<uint64_t, size * 2> sum_ab = fullSum<size>(a, b);
    std::array<uint64_t, size * 2> sum_all_low = fullSum<size>(lowHalf(sum_ab), c);
    std::array<uint64_t, size * 2> sum_all_high = fullSum<size>(highHalf(sum_ab), highHalf(sum_all_low));
    return concat(lowHalf(sum_all_low), lowHalf(sum_all_high));
}

std::array<uint64_t, 2> fullProduct(const uint64_t& a, const uint64_t& b) {
    uint64_t a_low = uint64_t(lowHalf(a));
    uint64_t a_high = uint64_t(highHalf(a));
    uint64_t b_low = uint64_t(lowHalf(b));
    uint64_t b_high = uint64_t(highHalf(b));

    auto prod_a_low_b_low = a_low * b_low;
    auto prod_a_low_b_high = a_low * b_high;
    auto prod_a_high_b_low = a_high * b_low;
    auto prod_a_high_b_high = a_high * b_high;

    std::array<uint64_t, 2> middle_term = fullSum(prod_a_low_b_high, prod_a_high_b_low);

    uint32_t prod0 = lowHalf(prod_a_low_b_low);

    uint64_t sum1 = uint64_t(highHalf(prod_a_low_b_low)) + uint64_t(lowHalf(middle_term[0]));
    uint32_t prod1 = lowHalf(sum1);

    uint64_t sum2 = uint64_t(highHalf(middle_term[0])) + uint64_t(lowHalf(prod_a_high_b_high)) + uint64_t(highHalf(sum1));
    uint32_t prod2 = lowHalf(sum2);

    uint64_t sum3 = uint64_t(highHalf(prod_a_high_b_high)) + uint64_t(lowHalf(middle_term[1])) + uint64_t(highHalf(sum2));
    uint32_t prod3 = lowHalf(sum3);

    return concat(concat(prod0, prod1), concat(prod2, prod3));
}








































