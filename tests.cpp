#include "tests.h"

#include <random>
#include <iostream>
#include <fstream>

#include "orderedpair.h"
#include "strings.h"
#include "biguint.h"
#include "biguint_math.h"


void TEST_split() {
    std::mt19937_64 rand;
    rand.seed(82736829347023);

    std::array<uint64_t, 8> uint512{};
    for(int i = 0;i < 8;i++) {
        uint512[i] = rand();
    }

    auto _2uint256 = split(uint512);
    auto uint256A = _2uint256.low;
    auto uint256B = _2uint256.high;

    auto _2uint128A = split(uint256A);
    auto uint128Aa = _2uint128A.low;
    auto uint128Ab = _2uint128A.high;

    auto _2uint128B = split(uint256B);
    auto uint128Ba = _2uint128B.low;
    auto uint128Bb = _2uint128B.high;

    auto _2uint64Aa = split(uint128Aa);
    auto _2uint64Ab = split(uint128Ab);
    auto _2uint64Ba = split(uint128Ba);
    auto _2uint64Bb = split(uint128Bb);

    std::cout << stringify0xSpaced(uint512) << "\n";
    std::cout << stringify0xSpaced(uint256B) << " " << stringify0xSpaced(uint256A) << "\n";
    std::cout << stringify0xSpaced(uint128Bb) << " " << stringify0xSpaced(uint128Ba) << " " << stringify0xSpaced(uint128Ab) << " " << stringify0xSpaced(uint128Aa) << "\n";
    std::cout << uint64ToHex(_2uint64Bb.high) << " " << uint64ToHex(_2uint64Bb.low) << " " << uint64ToHex(_2uint64Ba.high) << " " << uint64ToHex(_2uint64Ba.low) << " " << uint64ToHex(_2uint64Ab.high) << " " << uint64ToHex(_2uint64Ab.low) << " " << uint64ToHex(_2uint64Aa.high) << " " << uint64ToHex(_2uint64Aa.low) << "\n";
}

void TEST_fullSum64() {
    uint64_t a = 0xFFFFFFFFFFFFFFFFUL;
    uint64_t b = 0xFFFFFFFFFFFFFFFFUL;
    std::array<uint64_t, 2> sumab = fullSum(a, b);

    std::cout << uint64ToHex(sumab[1]) << " " << uint64ToHex(sumab[0]) << "\n";
}

void TEST_fullSum128() {
    std::ofstream file("128-bit-full-sum_TEST.json");
    std::mt19937_64 rand;
    rand.seed(7652367);

    file << "[\n";

    int iterC = 32;
    for(int i = 0;i < iterC;i++) {
        std::array<uint64_t, 2> a{};
        std::array<uint64_t, 2> b{};

        for(int i = 0;i < 2;i++) {
            a[i] = rand();
            b[i] = rand();
        }

        std::array<uint64_t, 4> sum = fullSum(a, b);

        file << "\t{\n\t\t\"a\": 0x" + stringify0x(a) + "n,\n\t\t\"b\": 0x" + stringify0x(b) + "n,\n\t\t\"sum\": 0x" + stringify0x(sum) + "n\n\t}";

        if(i < iterC - 1) {
            file << ",";
        }
        file << "\n";
    }

    file << "]\n";
    file.close();
}

void TEST_fullSum2048() {
    std::ofstream file("2048-bit-full-sum_TEST.json");
    std::mt19937_64 rand;
    rand.seed(5623);

    file << "[\n";

    int iterC = 32;
    for(int i = 0;i < iterC;i++) {
        std::array<uint64_t, 32> a{};
        std::array<uint64_t, 32> b{};

        for(int i = 0;i < 32;i++) {
            a[i] = rand();
            b[i] = rand();
        }

        std::array<uint64_t, 64> sum = fullSum(a, b);

        file << "\t{\n\t\t\"a\": 0x" + stringify0x(a) + "n,\n\t\t\"b\": 0x" + stringify0x(b) + "n,\n\t\t\"sum\": 0x" + stringify0x(sum) + "n\n\t}";

        if(i < iterC - 1) {
            file << ",";
        }
        file << "\n";
    }

    file << "]\n";
    file.close();
}

void TEST_fullProduct64() {
    uint64_t a = 0xFFFFFFFFFFFFFFFFUL;
    uint64_t b = 0xFFFFFFFFFFFFFFFFUL;
    std::array<uint64_t, 2> prodab = fullProduct(a, b);

    std::cout << uint64ToHex(prodab[1]) << " " << uint64ToHex(prodab[0]) << "\n";

    std::ofstream file("64-bit-full-product_TEST.json");
    std::mt19937_64 rand;
    rand.seed(98756235);
    file << "[\n";
    int iterC = 2048;
    for(int i = 0;i < iterC;i++) {
        uint64_t a = rand();
        uint64_t b = rand();
        std::array<uint64_t, 2> prodab = fullProduct(a, b);

        file << "\t{\n\t\t\"a\": 0x" + uint64ToHex(a) + "n,\n\t\t\"b\": 0x" + uint64ToHex(b) + "n,\n\t\t\"prod\": 0x" + uint64ToHex(prodab[1]) + uint64ToHex(prodab[0]) + "n\n\t}";
        if(i < iterC - 1) {
            file << ",";
        }
        file << "\n";
    }
    file << "]\n";

    file.close();
}

void TEST_expMultiply() {
    uint64_t lowHalf = 0x00000000FFFFFFFFUL;
    uint64_t highHalf = 0xFFFFFFFF00000000UL;

    uint64_t lowHalfProduct = lowHalf * lowHalf;
    OrderedPair<uint32_t> lpSplit = split(lowHalfProduct);
    OrderedPair<uint64_t> lpSplitFullPX2 = OrderedPair<uint64_t>{uint64_t(lpSplit.low) * 2, uint64_t(lpSplit.high) * 2};

    std::cout << uint64ToHex(lowHalfProduct) << "\n";
    std::cout << uint64ToHex(lpSplitFullPX2.high) << " " << uint64ToHex(lpSplitFullPX2.low) << "\n";
}
