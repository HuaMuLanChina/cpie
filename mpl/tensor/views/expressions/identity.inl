#include "mpl/core/shape.hpp"
#include "mpl/utls/shape_format.hxx"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename Data_Type, concepts::PieShape _Tshape, int Offset>
        class identity
        {
        public:
            using value_type = Data_Type;
            using shape = _Tshape;

            constexpr explicit identity()
            {
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using back2 = shape_idx::nback_t<sel, 2>;
                if constexpr (Offset > 0 ? shape_idx::front_t<back2>::value + Offset == shape_idx::back_t<back2>::value : shape_idx::front_t<back2>::value == shape_idx::back_t<back2>::value - Offset)
                    return 1;
                else
                    return 0;
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                using sel = shape_idx::select<K...>;
                using back2 = shape_idx::nback_t<sel, 2>;
                if constexpr (Offset > 0 ? shape_idx::front_t<back2>::value + Offset == shape_idx::back_t<back2>::value : shape_idx::front_t<back2>::value == shape_idx::back_t<back2>::value - Offset)
                    return 1;
                else
                    return 0;
            }
        };

    } // namespace views

    template <typename Data_Type, typename _Tshape, int Offset>
    constexpr auto x_identity()
    {
        return views::identity<Data_Type, _Tshape, Offset>();
    }

    template <typename Data_Type, t_dimension... Indices>
    constexpr auto x_identity()
    {
        return x_identity<Data_Type, shape_idx::shape<Indices...>, 0>();
    };

    template <typename Data_Type, int Offset, concepts::PieTensorLike _TensorLike>
    _NODISCARD constexpr auto x_identity_like(_MAYBE_UNUSED const _TensorLike &)
    {
        return x_identity<Data_Type, dimension_t<_TensorLike>, Offset>();
    }

    namespace traits
    {
        template <typename Data_Type, typename _Tshape, int Offset>
        struct is_bijective<identity<Data_Type, _Tshape, Offset>> : std::true_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(identity, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(_Tshape), CPIE_MACRO_TEMPLATE_ARGS1(Offset)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS_DEC1(_Tshape), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(int, Offset)),
            identity)
    } // namespace traits

} // namespace cpie::mpl