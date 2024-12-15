#include "mpl/core/shape.hpp"
#include "mpl/utls/shape_format.hxx"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename Shape>
        class broadcast_to
        {
            using old_shape = dimension_t<T>;

        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, std::add_const_t<T>, std::add_lvalue_reference_t<std::add_const_t<T>>>;
            using value_type = value_type_t<T>;
            using shape = shape_idx::broadcasting_shape_t<old_shape, Shape>;

            constexpr explicit broadcast_to(const T &v) : _ref{v}
            {
            }

            constexpr explicit broadcast_to(T &&v) : _ref{v}
            {
                static_assert(concepts::PieViewMoveConstructible<T>, "construct expression from temporary. check your expression.");
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using ref_sel = shape_idx::map_back_broadcasting_select_t<shape, sel, old_shape>;
                return cpie::get<ref_sel>(_ref);
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using ref_sel = shape_idx::map_back_broadcasting_select_t<shape, sel, old_shape>;
                return cpie::get<ref_sel>(_ref);
            }

        private:
            refer_type _ref;
        };

    } // namespace views

    template <typename Shape, typename T>
    constexpr auto x_broadcast_to(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::broadcast_to<NoRefer, Shape>(std::forward<T>(v));
    }

    namespace traits
    {
        template <typename T, typename Shape>
        struct is_bijective<broadcast_to<T, Shape>> : std::bool_constant<(std::is_same_v<dimension_t<T>, Shape> && is_bijective<T>::value)>
        {
        };

        template <typename T, typename Shape>
        struct trace<broadcast_to<T, Shape>>
        {
            using type = T;
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(broadcast_to, T, Shape, broadcast_to)

    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_WITH_TARGS(x_broadcast_to, CPIE_MACRO_ARG(typename Shape), Shape)
    } // namespace operators::pipes
} // namespace cpie