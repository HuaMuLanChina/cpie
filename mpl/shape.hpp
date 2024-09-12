#ifndef PIE_GEOMETRY_MPL_SHAPE_HPP
#define PIE_GEOMETRY_MPL_SHAPE_HPP

#include "mpl_common_defines.hpp"
#include "idx_sequence.hpp"
#include "utls/to_string.hpp"
#include "mpl/virtual_primary_template/type_name.hpp"

using namespace std::string_literals;

namespace cpie
{
    namespace mpl
    {
        /// @brief used to validating shape indices
        namespace shape_requires
        {
            /// @brief Vector Dimension constraint (Dim > N) && (Dim>0)
            /// @tparam Dim Dimension
            /// @tparam N compare to
            template <t_dimension Dim, t_dimension N>
            struct gt_than
            {
                static const bool value = (Dim > N);
            };

            /// @brief Vector Dimension constraint (Dim >= N) && (Dim>0)
            /// @tparam Dim Dimension
            /// @tparam N compare to
            template <t_dimension Dim, t_dimension N>
            struct gteq_than
            {
                static const bool value = (Dim >= N);
            };

            /// @brief Vector Dimension constraint (Dim == N) && (Dim>0)
            /// @tparam Dim Dimension
            /// @tparam N compare to
            template <t_dimension Dim, t_dimension N>
            struct equal
            {
                static const bool value = (Dim == N);
            };

            /// @brief empty shape makes no sense
            template <t_dimension... _Tindices>
            struct not_empty_shape
            {
                static constexpr bool value = sizeof...(_Tindices) > 0;
            };
        } /// shape_requires

        namespace concepts
        {
            template <typename T>
            concept PieShape = idx_seq::is_valid_shape_v<T>;
        } // namespace concepts

        namespace shape_idx
        {
            // using namespace idx_seq;
            using idx_seq::all_v;
            using idx_seq::back_t;
            using idx_seq::concatenate_t;
            using idx_seq::equal_v;
            using idx_seq::filter;
            using idx_seq::filter_x_compare_to;
            using idx_seq::front_t;
            using idx_seq::idx_sequence;
            using idx_seq::is_all_zeros_v;
            using idx_seq::is_empty_v;
            using idx_seq::nback_t;
            using idx_seq::nfront_t;
            using idx_seq::nth_t;
            using idx_seq::pop_back_t;
            using idx_seq::pop_front_t;
            using idx_seq::pop_nback_t;
            using idx_seq::pop_nfront_t;
            using idx_seq::push_back_t;
            using idx_seq::push_front_t;
            using idx_seq::remove_nth_t;
            using idx_seq::reverse_t;
            using idx_seq::is_valid_shape_v;
            using idx_seq::is_valid_select_v;

            template <t_dimension I, size_t Repeat>
            using repeat_t = idx_seq::repeat_t<t_dimension, I, Repeat>;

            /// @brief shape use indices to represent a numpy like shape;
            /// @tparam _Tindices indices at least have one index  empty indices makes no sense but have zero length idx_sequence
            template <t_dimension... _Tindices>
                requires shape_requires::not_empty_shape<_Tindices...>::value
            using shape = idx_seq::idx_sequence<t_dimension, _Tindices...>;

            /// @brief 对shape进行选择时的索引数组,类型和shape一样用于代码中语义区分
            template <t_dimension... _Tindices>
                requires shape_requires::not_empty_shape<_Tindices...>::value
            using select = idx_seq::idx_sequence<t_dimension, _Tindices...>;
            

            namespace details
            {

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

            template <concepts::PieShape S0, concepts::PieShape S1>
            inline constexpr bool is_shape_broadcasting_v = details::is_shape_broadcastingT<S0, S1>::value;

            template <concepts::PieShape _Tshape>
            using decay_t = typename details::decayT<_Tshape>::type;

            template <concepts::PieShape _Tshape0, concepts::PieShape _Tshape1>
            inline constexpr bool shape_equivalent_v = details::shape_equivalentT<_Tshape0, _Tshape1>::type::value;

            template <concepts::PieShape _Tshape>
            inline constexpr t_dimension prod_v = details::prodT<_Tshape>::value;

            template <concepts::PieShape _Tshape>
            inline constexpr bool is_shape_1_v = details::is_shape_1_T<_Tshape>::value;

            /// @brief use _Tselet as indices to select Base in form of 1 dimensional point indix as output;
            /// @tparam _Tselet idx_sequence type  select indices
            /// @tparam _Tshape Base shape type
            template <concepts::PieShape _Tshape, typename _Tselet>
                requires(is_valid_select_v<_Tshape,_Tselet>)
            constexpr t_dimension map_select_2_linear_v = details::map_select_2_linearT<_Tshape, _Tselet>::value;

            /// @brief use _Tselet as indices to select Base in form of 1 dimensional point indix as output;
            /// @tparam _Tindices idx_sequence type  select indices
            /// @tparam _Tshape Base shape type
            template <concepts::PieShape _Tshape, t_dimension... _Tindices>
            constexpr t_dimension map_indices_2_linear_v = map_select_2_linear_v<_Tshape, select<_Tindices...>>;

            template <concepts::PieShape _Tshape, t_dimension K>
            using map_linear_2_select_t = details::map_linear_2_selectT<_Tshape, K>::type;

            template <concepts::PieShape _Tshape>
            using to_max_selection_idx = details::to_max_selection_idxT<_Tshape>::type;

            /// @brief select indices dec by 1
            /// @tparam _Tselet idx_sequence type  select indices
            /// @tparam _Tshape Base shape type
            template <concepts::PieShape _Tshape, typename _Tselet>
            using dec_t = map_linear_2_select_t<_Tshape, map_select_2_linear_v<_Tshape, _Tselet> - 1>;

            /// @brief select indices inc by 1
            /// @tparam _Tselet idx_sequence type  select indices
            /// @tparam _Tshape Base shape type
            template <concepts::PieShape _Tshape, typename _Tselet>
            using inc_t = map_linear_2_select_t<_Tshape, map_select_2_linear_v<_Tshape, _Tselet> + 1>;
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

#endif