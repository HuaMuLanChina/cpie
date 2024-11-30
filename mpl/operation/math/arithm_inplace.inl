#include "mpl/algorithm/broadcasting.hpp"
#include "mpl/algorithm/element_wise.hpp"

namespace cpie::mpl
{
#pragma region Arithmetic

    // inplace op
    inline constexpr concepts::PieTensorLikeRef auto &i_add(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        alg::inplace_shape_broadcasting_op<std::plus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
        return lhs;
    }
    inline constexpr concepts::PieTensorLikeRef auto &i_add_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask)
    {
        alg::inplace_shape_broadcasting_mop<std::plus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask));
        return lhs;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_subtract(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        alg::inplace_shape_broadcasting_op<std::minus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
        return lhs;
    }
    inline constexpr concepts::PieTensorLikeRef auto &i_subtract_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask)
    {
        alg::inplace_shape_broadcasting_mop<std::minus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask));
        return lhs;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_multiply(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        alg::inplace_shape_broadcasting_op<std::multiplies>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
        return lhs;
    }
    inline constexpr concepts::PieTensorLikeRef auto &i_multiply_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask)
    {
        alg::inplace_shape_broadcasting_mop<std::multiplies>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask));
        return lhs;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_divide(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        alg::inplace_shape_broadcasting_op<std::divides>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
        return lhs;
    }
    inline constexpr concepts::PieTensorLikeRef auto &i_divide_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask)
    {
        alg::inplace_shape_broadcasting_mop<std::divides>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask));
        return lhs;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_mod(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs)
    {
        alg::inplace_shape_broadcasting_op<std::modulus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs));
        return lhs;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_mod_m(concepts::PieTensorLikeRef auto &&lhs, concepts::PieTensorLikeRef auto &&rhs, concepts::PieMask auto &&mask)
    {
        alg::inplace_shape_broadcasting_mop<std::modulus>(static_cast<decltype(lhs)>(lhs), static_cast<decltype(rhs)>(rhs), static_cast<decltype(mask)>(mask));
        return lhs;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_negative(concepts::PieTensorLikeRef auto &&arg)
    {
        alg::inplace_element_wise_op<std::negate>(static_cast<decltype(arg)>(arg));
        return arg;
    }

    inline constexpr concepts::PieTensorLikeRef auto &i_negative_m(concepts::PieTensorLikeRef auto &&arg, concepts::PieMask auto &&mask)
    {
        alg::inplace_element_wise_mop<std::negate>(static_cast<decltype(arg)>(arg), static_cast<decltype(mask)>(mask));
        return arg;
    }
#pragma endregion

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE(i_add)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE(i_subtract)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE(i_multiply)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE(i_divide)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE(i_mod)
        CPIE_MPL_PIPES_DEF_INPLACE(i_negative)

        CPIE_MPL_PIPES_BINARY_DEF_INPLACE_MASK(i_add_m)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE_MASK(i_subtract_m)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE_MASK(i_multiply_m)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE_MASK(i_divide_m)
        CPIE_MPL_PIPES_BINARY_DEF_INPLACE_MASK(i_mod_m)
        CPIE_MPL_PIPES_DEF_INPLACE_MASK(i_negative_m)
    } // namespace operators::pipes
}