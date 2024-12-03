#include "bigT.hpp"

#include "mpl/tensor.hpp"
#include "mpl/op_math.hpp"
#include "mpl/utls/for_broadcasting_i.hpp"

using namespace cpie;

template <size_t N>
struct for_each_i
{
    static const size_t N1 = N / 2;
    static const size_t N2 = N - N1;

    template <size_t Offset, typename F>
    constexpr static inline void apply(F &f)
    {
        for_each_i<N1>::template apply<Offset>(f);      // 8 5 - (4 5)(4 9) -(2,5)(2,7)
        for_each_i<N2>::template apply<Offset + N1>(f); // 9 13
    }
};

template <>
struct for_each_i<3>
{
    template <size_t Offset, typename F>
    constexpr static inline void apply(F &f)
    {
        f(std::integral_constant<size_t, Offset>());
        f(std::integral_constant<size_t, Offset + 1>());
        f(std::integral_constant<size_t, Offset + 2>());
    }
};

template <>
struct for_each_i<2>
{
    template <size_t Offset, typename F>
    constexpr static inline void apply(F &f)
    {
        f(std::integral_constant<size_t, Offset>());
        f(std::integral_constant<size_t, Offset + 1>());
    }
};

template <>
struct for_each_i<1>
{
    template <size_t Offset, typename F>
    constexpr static inline void apply(F &f)
    {
        f(std::integral_constant<size_t, Offset>());
    }
};

template <>
struct for_each_i<0>
{
    template <size_t Offset, typename F>
    constexpr static inline void apply(F &f)
    {
    }
};

void test_big()
{
    std::cout << "------------------test_big------------------" << std::endl;
    using shape0 = shape_idx::shape<11, 11>;
    using shape1 = shape_idx::shape<1>;

    using T = tensor<float, shape0>;
    T v{};
    // repr(v);

    utls::for_shape_i<shape_idx::select<0, 0, 1>, shape_idx::select<1, 2, 1>>(
        [&](auto... i)
        {
            ((std::cout << i << ' '), ...);
            std::cout << std::endl;
        });
    utls::details::for_shape_iv2T<shape_idx::select<1, 0>, shape_idx::select<2, 3>>::apply(f);
    // utls::details::for_shape_iv2T<shape_idx::select<1, 2, 1>>::apply(f);
}