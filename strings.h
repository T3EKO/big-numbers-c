#pragma once

#include <cstdint>
#include <bitset>
#include <sstream>
#include <iomanip>



// converts a 64-bit integer into a hexadecimal string
std::string uint64ToHex(uint64_t uint64) {
    std::stringstream stream;
    stream << std::setfill('0') << std::setw(sizeof(uint64_t) * 2)
           << std::hex << uint64;
    return stream.str();
}

// converts a 32-bit integer into a hexadecimal string
std::string uint32ToHex(uint32_t uint32) {
    std::stringstream stream;
    stream << std::setfill('0') << std::setw(sizeof(uint32_t) * 2)
           << std::hex << uint32;
    return stream.str();
}

// converts a list of 64-bit integers into a binary string with seperators
template <uint64_t size>
std::string stringify0bSpaced(std::array<uint64_t, size> num) {
    std::string str;

    for(int i = size - 1;i >= 0;i--) {
        str += std::bitset<64>{num[i]}.to_string();
        if(i > 0) {
            str += "_";
        }
    }

    return str;
}

// converts a list of 64-bit integers into a hexadecimal string with seperators
template <uint64_t size>
std::string stringify0xSpaced(std::array<uint64_t, size> num) {
    std::string str;

    for(int i = size - 1;i >= 0;i--) {
        str += uint64ToHex(num[i]);
        if(i > 0) {
            str += "_";
        }
    }

    return str;
}

template <uint64_t size>
std::string stringify0x(std::array<uint64_t, size> num) {
    std::string str;

    for(int i = size - 1;i >= 0;i--) {
        str += uint64ToHex(num[i]);
    }

    return str;
}
