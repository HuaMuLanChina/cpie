#include "mpl/virtual_primary_template.hpp"
#include "mpl/utls/shape_format.hxx"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"
#include "mpl/algorithm/accumulate.hpp"
#include "mpl/tensor/views/sub.hpp"
#include "mpl/core/slice.hpp"

namespace cpie
{
    namespace views
    {
        namespace details
        {
            template <typename old_shape, typename sel, t_normalized_axis N_AXIS, bool keepdims, bool acc_axis_last>
            struct acc_sliceT;

            template <typename old_shape, typename sel, bool keepdims>
            struct acc_sliceT<old_shape, sel, 0, keepdims, false>
            {
                using _sel = std::conditional_t<keepdims, shape_idx::pop_front_t<sel>, sel>;
                using type = views::shape_slc::_lranges_from_select_r<old_shape, _sel>;
            };

            template <typename old_shape, typename sel, t_normalized_axis N_AXIS, bool keepdims>
            struct acc_sliceT<old_shape, sel, N_AXIS, keepdims, true>
            {
                using _sel = std::conditional_t<keepdims, shape_idx::pop_front_t<sel>, sel>;
                using type = views::shape_slc::lranges_from_select<old_shape, _sel>;
            };

            template <typename old_shape, typename sel, t_normalized_axis N_AXIS, bool keepdims>
            struct acc_sliceT<old_shape, sel, N_AXIS, keepdims, false>
            {
                using _sel = std::conditional_t<keepdims, shape_idx::pop_front_t<sel>, sel>;
                using _front = shape_idx::nfront_t<_sel, N_AXIS>;
                using _back = shape_idx::pop_nfront_t<_sel, N_AXIS>;
                using type = views::shape_slc::lranges_from_select_m<old_shape, _front, _back>;
            };
        } // namespace details

        template <concepts::PieTensorLike T, typename BinaryOp, t_normalized_axis N_AXIS, bool keepdims>
        class acc
        {
            using old_shape = dimension_t<T>;

        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, std::add_const_t<T>, std::add_lvalue_reference_t<std::add_const_t<T>>>;
            using value_type = value_type_t<T>;
            using shape = alg::accumulate_result_shape_t<T, N_AXIS, keepdims>;

            constexpr explicit acc(const T &v, BinaryOp bop) : _ref{v}, _op{bop}
            {
            }

            constexpr explicit acc(T &&v, BinaryOp bop) : _ref{v}, _op{bop}
            {
                static_assert(concepts::PieViewMoveConstructible<T>, "construct expression from temporary. check your expression.");
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using slc = details::acc_sliceT<old_shape, sel, N_AXIS, keepdims, N_AXIS == old_shape::size() - 1>::type;
                auto x = x_slice<slc>(_ref);
                return alg::accumulate(x, _op);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using slc = details::acc_sliceT<old_shape, sel, N_AXIS, keepdims, N_AXIS == old_shape::size() - 1>::type;
                auto x = x_slice<slc>(_ref);
                return alg::accumulate(x, _op);
            }

        private:
            BinaryOp _op;
            refer_type _ref;
        };

    } // namespace views

    template <t_normalized_axis N_AXIS, bool keepdims, typename T, typename BinaryOp>
    _NODISCARD constexpr auto x_acc(T &&v, BinaryOp bop)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::acc<NoRefer, BinaryOp, N_AXIS, keepdims>(std::forward<T>(v), bop);
    }

    template <t_axis AXIS, bool keepdims, typename T, typename BinaryOp>
    _NODISCARD constexpr auto x_Acc(T &&v, BinaryOp bop)
    {
        return x_acc<shape_idx::axis_v<dimension_t<T>, AXIS>, keepdims>(v, bop);
    }

    template <t_normalized_axis N_AXIS, template <typename> class TBinary, bool keepdims, typename T>
    _NODISCARD constexpr auto x_acc(T &&v)
    {
        using BinaryOP = TBinary<value_type_t<T>>;
        return x_acc<N_AXIS, keepdims>(v, BinaryOP{});
    }

    template <t_axis AXIS, template <typename> class TBinary, bool keepdims, typename T>
    _NODISCARD constexpr auto x_Acc(T &&v)
    {
        return x_acc<shape_idx::axis_v<dimension_t<T>, AXIS>, TBinary, keepdims>(v);
    }

    namespace traits
    {
        template <typename T, typename BinaryOp, t_normalized_axis N_AXIS, bool keepdims>
        struct is_bijective<acc<T, BinaryOp, N_AXIS, keepdims>> : std::false_type
        {
        };

        template <typename T, typename BinaryOp, t_normalized_axis N_AXIS, bool keepdims>
        struct trace<acc<T, BinaryOp, N_AXIS, keepdims>>
        {
            using type = T;
        };

        CPIE_EXP_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(acc, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(BinaryOp), CPIE_MACRO_TEMPLATE_ARGS1(N_AXIS), CPIE_MACRO_TEMPLATE_ARGS1(keepdims)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_ARGS_DEC1(BinaryOp), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_normalized_axis, N_AXIS), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(bool, keepdims)),
            acc)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_WITH_TARGS(x_acc,
                                      CPIE_MACRO_ARG(t_normalized_axis N_AXIS, template <typename> class TBinary, bool keepdims),
                                      CPIE_MACRO_ARG(N_AXIS, TBinary, keepdims))

        CPIE_MPL_PIPES_DEF_WITH_TARGS_FN(x_acc,
                                         CPIE_MACRO_ARG(t_normalized_axis N_AXIS, bool keepdims),
                                         CPIE_MACRO_ARG(N_AXIS, keepdims),
                                         CPIE_MACRO_ARG(typename BinaryOp),
                                         BinaryOp)

        CPIE_MPL_PIPES_DEF_WITH_TARGS(x_Acc,
                                      CPIE_MACRO_ARG(t_axis AXIS, template <typename> class TBinary, bool keepdims),
                                      CPIE_MACRO_ARG(AXIS, TBinary, keepdims))

        CPIE_MPL_PIPES_DEF_WITH_TARGS_FN(x_Acc,
                                         CPIE_MACRO_ARG(t_axis AXIS, bool keepdims),
                                         CPIE_MACRO_ARG(AXIS, keepdims),
                                         CPIE_MACRO_ARG(typename BinaryOp),
                                         BinaryOp)
    } // namespace operators::pipes

} // namespace cpie
