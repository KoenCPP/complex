// Tests for koen::complex. Nearly all of them are static_asserts: if one is
// wrong the file does not build. Every constant is a small integer, so the
// arithmetic is exact in binary64 and == is legitimate. Do not add values
// like 0.1; those round.
#include "complex.hpp"

#undef NDEBUG
#include <cassert>
#include <concepts>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>

using koen::complex;
using koen::operator""_i;

// --- point checks ---------------------------------------------------------
static_assert(complex{1, 2} + complex{3, 4} == complex{4, 6});
static_assert(complex{1, 1} * complex{1, 1} == complex{0, 2});   // (1+i)^2 = 2i
static_assert(1.0 + complex{0, 1} == complex{1, 1});             // double converts, free operator applies
static_assert(-complex{1, -2} == complex{-1, 2});
static_assert(complex{3, 4}.conjugate() == complex{3, -4});
static_assert(1.0 + 2.0_i == complex{1, 2});
static_assert(complex{} == complex{0, 0});
static_assert(complex{0, 1} * complex{0, 1} == complex{-1});     // i^2 = -1

// --- algebraic laws: test the structure, not just points ------------------
namespace laws {
    constexpr complex z{1, 2};
    constexpr complex w{3, -1};
    constexpr complex v{-2, 5};

    static_assert(z + w == w + z);
    static_assert(z * w == w * z);
    static_assert((z + w) + v == z + (w + v));
    static_assert(z * (w + v) == z * w + z * v);
    static_assert(z + complex{} == z);
    static_assert(z * complex{1} == z);
    static_assert(z + (-z) == complex{});
    static_assert(z - w == z + (-w));
}

// --- conjugation and modulus ----------------------------------------------
namespace conj_laws {
    constexpr complex z{1, 2};
    constexpr complex w{3, -1};

    static_assert(z.conjugate().conjugate() == z);
    static_assert((z * w).conjugate() == z.conjugate() * w.conjugate());
    static_assert(z * z.conjugate() == complex{5});                      // z * conj(z) = |z|^2
    static_assert(complex{3, 4}.modulus_squared() == 25.0);
    static_assert((z * w).modulus_squared() == z.modulus_squared() * w.modulus_squared());
}

// --- division ---------------------------------------------------------------
namespace div_laws {
    static_assert(complex{1} / complex{0, 1} == complex{0, -1});         // 1/i = -i
    static_assert(complex{-1, 7} / complex{1, 1} == complex{3, 4});      // (3+4i)(1+i) = -1+7i
    static_assert((complex{-1, 7} / complex{1, 1}) * complex{1, 1} == complex{-1, 7});
}

// --- mutation, aliasing, value semantics ------------------------------------
static_assert([] { complex z{1, 2}; z += complex{3, 4}; return z == complex{4, 6}; }());
static_assert([] { complex z{1, 2}; z *= complex{3, -1}; return z == complex{1, 2} * complex{3, -1}; }());
static_assert([] { complex z{0, 1}; z *= z; return z == complex{-1}; }());        // aliasing through *=
static_assert([] { complex z{3, 4}; z /= z; return z == complex{1}; }());         // aliasing through /=
static_assert([] { complex z{1, 2}; z -= z; return z == complex{}; }());
static_assert([] { complex z{1, 1}; (z += complex{2, 2}) += complex{3, 3}; return z == complex{6, 6}; }());
static_assert([] { complex z{1, 2}; complex copy = z; copy += complex{1, 1};
                   return z == complex{1, 2} && copy == complex{2, 3}; }());

// --- the shape of the type ----------------------------------------------------
static_assert(std::regular<complex>);
static_assert(!std::totally_ordered<complex>);           // deliberately no order

template <typename T>
constexpr bool orderable = requires(T a, T b) { a < b; };   // must go through a template to be false, not an error
static_assert(!orderable<complex>);
static_assert(orderable<double>);

static_assert(std::is_trivially_copyable_v<complex>);
static_assert(std::is_nothrow_default_constructible_v<complex>);
static_assert(sizeof(complex) == 2 * sizeof(double));

int main()
{
    assert((complex{3, 4}.modulus() == 5.0));

    std::ostringstream out;
    out << complex{1, 2} * complex{3, -1};
    assert(out.str() == "5 + 5i");

    bool threw = false;
    try { complex z{1, 1}; z /= complex{}; } catch (const std::domain_error&) { threw = true; }
    assert(threw);

    std::cout << "All tests passed.\n";
    std::cout << "(1+2i)(3-1i) = " << complex{1, 2} * complex{3, -1} << '\n';
}
