#include "mpl/shape.hpp"
#include "mpl/utls/shape_format.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        namespace details
        {
            template <typename _Tshape>
            struct is_identity
            {
                using back2 = shape_idx::nback_t<_Tshape, 2>;
                constexpr static bool value = _Tshape::size() > 1 && (shape_idx::front_t<back2>::value == shape_idx::back_t<back2>::value);
            };

        } // namespace details

        template <typename Data_Type, concepts::PieShape _Tshape>
            requires(details::is_identity<_Tshape>::value)//last 2 dimension equal
        class identity
        {
        public:
            using value_type = Data_Type;
            using shape = _Tshape;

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

        template <typename Data_Type, typename _Tshape>
        constexpr auto make_exp_identity::make_view()
        {
            return identity<Data_Type, _Tshape>();
        };
    } // namespace views

    template <typename Data_Type, t_dimension... Indices>
    constexpr auto x_id()
    {
        return views::make_exp_identity::make_view<Data_Type, shape_idx::shape<Indices...>>();
    };

    namespace traits
    {
        template <typename Data_Type, typename _Tshape>
        struct is_contiguous<identity<Data_Type, _Tshape>> : std::false_type
        {
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(identity, Data_Type, _Tshape, identity)
    } // namespace traits

} // namespace cpie::mpl