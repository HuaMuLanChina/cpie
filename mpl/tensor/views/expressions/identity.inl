#include "mpl/shape.hpp"
#include "mpl/utls/shape_format.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        template <typename Data_Type, t_dimension D, t_dimension Rank>
        class identity
        {
        public:
            using value_type = Data_Type;
            using shape = shape_idx::repeat_t<D, Rank>;

            constexpr explicit identity()
            {
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr value_type get() const
            {
                using sel = shape_idx::map_linear_2_select_t<shape, K>;
                using back2 = shape_idx::nback_t<sel, 2>;
                if constexpr (shape_idx::front_t<back2>::value == shape_idx::back_t<back2>::value)
                    return 1;
                else
                    return 0;
            }

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension... K>
                requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
            constexpr value_type get() const
            {
                using sel = shape_idx::select<K...>;
                using back2 = shape_idx::nback_t<sel, 2>;
                if constexpr (shape_idx::front_t<back2>::value == shape_idx::back_t<back2>::value)
                    return 1;
                else
                    return 0;
            }
        };

        template <typename Data_Type, t_dimension D, t_dimension Rank>
        constexpr auto make_exp_identity::make_view()
        {
            return identity<Data_Type, D, Rank>();
        };
    } // namespace views

    template <typename Data_Type, t_dimension D, t_dimension Rank>
    constexpr auto x_id()
    {
        return views::make_exp_identity::make_view<Data_Type, D, Rank>();
    };

    namespace traits
    {
        template <typename Data_Type, t_dimension D, t_dimension Rank>
        struct is_contiguous<identity<Data_Type, D, Rank>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS3(identity, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(D), CPIE_MACRO_TEMPLATE_ARGS1(Rank)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_dimension, D), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(t_dimension, Rank)),
            identity)
    } // namespace traits

} // namespace cpie::mpl