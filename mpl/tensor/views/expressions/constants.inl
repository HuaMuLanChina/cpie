#include "mpl/utls/shape_format.hxx"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename T, T _Value, concepts::PieShape _Tshape>
        class constants
        {
        public:
            using value_type = T;
            using shape = _Tshape;

            constexpr explicit constants()
            {
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                return _Value;
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                return _Value;
            }
        };
    } // namespace views

    template <typename T, T _Value, concepts::PieShape _Tshape>
    constexpr auto x_constants()
    {
        return views::constants<T, _Value, _Tshape>();
    }

    template <typename T, T _Value, t_dimension... Indices>
    constexpr auto x_constants()
    {
        return x_constants<T, _Value, shape_idx::shape<Indices...>>();
    }

    template <typename T, T _Value, concepts::PieTensorLike _TensorLike>
    constexpr auto x_constants_like(const _TensorLike &)
    {
        return x_constants<T, _Value, dimension_t<_TensorLike>>();
    }

    namespace traits
    {
        template <typename T, T _Value, typename _Tshape>
        struct is_bijective<constants<T, _Value, _Tshape>> : std::true_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(constants, CPIE_MACRO_TEMPLATE_ARGS1(T), CPIE_MACRO_TEMPLATE_ARGS1(_Value), CPIE_MACRO_TEMPLATE_ARGS1(_Tshape)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(T), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(T, _Value), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_Tshape)),
            constants)
    } // namespace traits
}