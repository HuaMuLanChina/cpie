// #ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ACCUMULATE_HXX
// #define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ACCUMULATE_HXX

// #include "mpl/virtual_primary_template.hpp"

// #define TRAITS_DECLARE(X)                                           \
//     template <typename _TensorLike, typename _BinaryOp, typename I> \
//     struct X<accumulate<_TensorLike, _BinaryOp, I>>;

// namespace cpid::mpl
// {
//     namespace views
//     {
//         template <typename _TensorLike, typename _BinaryOp, typename I = float>
//         class accumulate;

//         struct make_exp_accumulate
//         {
//             template <typename _BinaryOp, typename _TensorLike, typename I = float>
//             constexpr static auto make_view(const _TensorLike &t);
//         };
//     } // namespace views

//     template <typename _BinaryOp, typename _TensorLike, typename I>
//     constexpr auto acc(const _TensorLike &t, const I &initial = I{});

//     namespace traits
//     {
//         using namespace views;

//         TRAITS_DECLARE(is_const)
//         TRAITS_DECLARE(is_contiguous)
//         TRAITS_DECLARE(is_view)
//         TRAITS_DECLARE(dimension)
//         TRAITS_DECLARE(value_type)
//         TRAITS_DECLARE(type_name)
//         TRAITS_DECLARE(repr)

//         template <typename _TensorLike, typename _BinaryOp, t_dimension... K>
//         struct access<accumulate<_TensorLike, _BinaryOp>, K...>;
//     } // namespace traits
// } // namespace cpid::mpl
// #undef TRAITS_DECLARE

// #endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_ACCUMULATE_HXX