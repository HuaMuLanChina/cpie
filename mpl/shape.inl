
#include "mpl_common_defines.hpp"
#include "idx_sequence.hpp"
#include "utls/to_string.hpp"
#include "mpl/virtual_primary_template/type_name.hpp"

using namespace std::string_literals;

namespace cpie
{
    namespace mpl
    {
        namespace shape_idx
        {
            namespace details
            {
                template <t_dimension... _Tindices>
                struct is_empty_indicesT
                {
                    static constexpr bool value = sizeof...(_Tindices) == 0;
                };

                template <concepts::PieShape _Tshape>
                // shape<> decay_t to shape<1> is not allowed
                struct decayT
                {
                    // shape<1>,shape<1,1,1,1> decay_t to shape<1>
                    using _decayed_type = filter<_Tshape, filter_x_compare_to<t_dimension, 1>::is_equal_to>;
                    using type = std::conditional_t<is_empty_v<_decayed_type>, shape<1>, _decayed_type>;
                };

                template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
                struct shape_equivalentT
                {
                    using _d0 = typename decayT<_Tshape0>::type;
                    using _d1 = typename decayT<_Tshape1>::type;
                    using type = idx_seq::details::AllT<_d0, _d1, std::equal_to>::type;
                };

                template <concepts::PieShape _Tshape>
                struct prodT
                {
                };

                template <t_dimension... _Tindices>
                struct prodT<shape<_Tindices...>>
                {
                    static constexpr t_dimension value = (... * _Tindices);
                };

                template <concepts::PieShape _Tshape>
                struct to_max_selection_idxT
                {
                };

                template <t_dimension Head, t_dimension... _Tindices>
                struct to_max_selection_idxT<shape<Head, _Tindices...>>
                {
                    using type = push_front_t<typename to_max_selection_idxT<shape<_Tindices...>>::type, Head - 1>;
                };

                template <t_dimension Last>
                struct to_max_selection_idxT<shape<Last>>
                {
                    using type = shape<Last - 1>;
                };

                // template <>
                // struct prodT<shape<>>
                // {
                //     static constexpr t_dimension value = 0;
                // };

                template <concepts::PieShape _Tshape>
                struct is_shape_1_T : std::false_type
                {
                };

                template <>
                struct is_shape_1_T<shape<1>> : std::true_type
                {
                };

                template <concepts::PieShape _Tshape, typename _Tselet>
                struct map_select_2_linearT
                {
                };

                template <concepts::PieShape _Tshape, t_dimension _FirstI, t_dimension... _Indices>
                struct map_select_2_linearT<_Tshape, select<_FirstI, _Indices...>>
                {
                    using _remove_first_shape = pop_front_t<_Tshape>;
                    static constexpr t_dimension value = _FirstI * prodT<_remove_first_shape>::value + map_select_2_linearT<_remove_first_shape, select<_Indices...>>::value;
                };

                template <concepts::PieShape _Tshape, t_dimension _Last>
                struct map_select_2_linearT<_Tshape, select<_Last>>
                {
                    static constexpr t_dimension value = _Last;
                };

                template <concepts::PieShape _Tshape, t_dimension I>
                struct map_linear_2_selectT
                {
                    using _remove_first_shape = pop_front_t<_Tshape>;
                    using type = push_front_t<typename map_linear_2_selectT<_remove_first_shape, I % prodT<_remove_first_shape>::value>::type, I / prodT<_remove_first_shape>::value>;
                };

                template <t_dimension idx, t_dimension I>
                struct map_linear_2_selectT<shape<idx>, I>
                {
                    using type = shape<I>;
                };

                /// @brief test shape1 can brodcast into shape0
                /// @tparam S0 shape0
                /// @tparam S1 shape1
                template <concepts::PieShape S0, concepts::PieShape S1>
                struct is_shape_broadcastingT;

                template <concepts::PieShape S0, concepts::PieShape S1>
                struct is_shape_broadcastingT
                {
                    using _front = front_t<S0>;
                    using _remove_front = pop_front_t<S0>;
                    static constexpr bool value = is_shape_broadcastingT<_remove_front, S1>::value;
                };

                /// @brief 匹配
                template <concepts::PieShape S>
                struct is_shape_broadcastingT<S, S>
                {
                    static constexpr bool value = true;
                };

                /// @brief 没有找到匹配
                template <concepts::PieShape S1>
                struct is_shape_broadcastingT<idx_seq::idx_sequence<t_dimension>, S1>
                {
                    static constexpr bool value = false;
                };

                /// @brief shape<1> 都能匹配
                template <concepts::PieShape S0>
                struct is_shape_broadcastingT<S0, shape<1>>
                {
                    static constexpr bool value = true;
                };

            } // namespace details
        } // namespace idx_shape

        namespace traits
        {
            template <t_dimension... _Tindices>
            struct type_name<shape_idx::shape<_Tindices...>>
            {
                inline constexpr static const std::string name()
                {
                    const std::string a = (... + (utls::itos<_Tindices>() + ","));
                    const std::string b = "(" + a.substr(0, a.size() - 1) + ")";
                    return b;
                }
            };
        }
    } // namespace mpl
} // namespace cpie