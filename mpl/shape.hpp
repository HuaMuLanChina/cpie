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

        namespace shape_idx
        {
            // using namespace idx_seq;
            using idx_seq::idx_sequence;
            using idx_seq::all_v;
            using idx_seq::back_t;
            using idx_seq::concatenate_t;
            using idx_seq::equal_v;
            using idx_seq::filter;
            using idx_seq::filter_x_compare_to;
            using idx_seq::front_t;
            using idx_seq::is_empty_v;
            using idx_seq::nth_t;
            using idx_seq::pop_back_t;
            using idx_seq::pop_front_t;
            using idx_seq::pop_nback_t;
            using idx_seq::pop_nfront_t;
            using idx_seq::push_back_t;
            using idx_seq::push_front_t;
            using idx_seq::reverse_t;
            using idx_seq::nback_t;
            using idx_seq::nfront_t;
            using idx_seq::remove_nth_t;

            template<t_dimension I, size_t Repeat>
            using repeat_t = idx_seq::repeat_t<t_dimension, I, Repeat>;

            /// @brief shape use indices to represent a numpy like shape;
            /// @tparam _Tindices indices at least have one index  empty indices makes no sense but have zero length idx_sequence
            template <t_dimension... _Tindices>
                requires shape_requires::not_empty_shape<_Tindices...>::value
            using shape = idx_seq::idx_sequence<t_dimension, _Tindices...>;

            namespace details
            {
                template <typename _Tshape>
                // shape<> decay_t to shape<1> is not allowed
                    requires(!is_empty_v<_Tshape>)
                struct decayT
                {
                    // shape<1>,shape<1,1,1,1> decay_t to shape<1>
                    using _decayed_type = filter<_Tshape, filter_x_compare_to<t_dimension, 1>::is_equal_to>;
                    using type = std::conditional_t<is_empty_v<_decayed_type>, shape<1>, _decayed_type>;
                };

                template <typename _Tshape0, typename _Tshape1>
                // no empty shape compare
                    requires(!is_empty_v<_Tshape0>) && (!is_empty_v<_Tshape1>)
                struct shape_equivalentT
                {
                    using _d0 = typename decayT<_Tshape0>::type;
                    using _d1 = typename decayT<_Tshape1>::type;
                    using type = idx_seq::details::AllT<_d0, _d1, std::equal_to>::type;
                };

                template <typename _Tshape>
                struct prodT
                {
                };

                template <t_dimension... _Tindices>
                struct prodT<shape<_Tindices...>>
                {
                    static constexpr t_dimension value = (... * _Tindices);
                };

                // template <>
                // struct prodT<shape<>>
                // {
                //     static constexpr t_dimension value = 0;
                // };

                template <typename _Tshape>
                struct is_shape_1_T : std::false_type
                {
                };

                template <>
                struct is_shape_1_T<shape<1>> : std::true_type
                {
                };

                template <typename _Tshape, typename _Tselet>
                struct map_shape_2_linearT
                {
                };

                template <typename _Tshape, t_dimension _FirstI, t_dimension... _Indices>
                struct map_shape_2_linearT<_Tshape, shape<_FirstI, _Indices...>>
                {
                    using _remove_first_shape = pop_front_t<_Tshape>;
                    static constexpr t_dimension value = _FirstI * prodT<_remove_first_shape>::value + map_shape_2_linearT<_remove_first_shape, shape<_Indices...>>::value;
                };

                template <typename _Tshape, t_dimension _Last>
                struct map_shape_2_linearT<_Tshape, shape<_Last>>
                {
                    static constexpr t_dimension value = _Last;
                };

                template <typename _Tshape, t_dimension I>
                struct map_linear_2_shapeT
                {
                    using _remove_first_shape = pop_front_t<_Tshape>;
                    using type = push_front_t<typename map_linear_2_shapeT<_remove_first_shape, I % prodT<_remove_first_shape>::value>::type, I / prodT<_remove_first_shape>::value>;
                };

                template <t_dimension idx, t_dimension I>
                struct map_linear_2_shapeT<shape<idx>, I>
                {
                    using type = shape<I>;
                };

                /// @brief test shape1 can brodcast into shape0 
                /// @tparam S0 shape0
                /// @tparam S1 shape1
                template <typename S0, typename S1>
                struct is_shape_broadcastingT;

                template <typename S0, typename S1>
                struct is_shape_broadcastingT
                {
                    using _front = front_t<S0>;
                    using _remove_front = pop_front_t<S0>;
                    static constexpr bool value = is_shape_broadcastingT<_remove_front, S1>::value;
                };

                /// @brief 匹配
                template <typename S>
                struct is_shape_broadcastingT<S, S>
                {
                    static constexpr bool value = true;
                };

                /// @brief 没有找到匹配
                template <typename S1>
                struct is_shape_broadcastingT<idx_seq::idx_sequence<t_dimension>, S1>
                {
                    static constexpr bool value = false;
                };

                /// @brief shape<1> 都能匹配
                template <typename S0>
                struct is_shape_broadcastingT<S0, shape<1>>
                {
                    static constexpr bool value = true;
                };

            } // namespace details

            template <typename S0, typename S1>
            inline constexpr bool is_shape_broadcasting_v = details::is_shape_broadcastingT<S0, S1>::value;

            template <typename _Tshape>
            using decay_t = typename details::decayT<_Tshape>::type;

            template <typename _Tshape0, typename _Tshape1>
            inline constexpr bool shape_equivalent_v = details::shape_equivalentT<_Tshape0, _Tshape1>::type::value;

            template <typename _Tshape>
            inline constexpr t_dimension prod_v = details::prodT<_Tshape>::value;

            template <typename _Tshape>
            inline constexpr bool is_shape_1_v = details::is_shape_1_T<_Tshape>::value;

            /// @brief use _Tselet as indices to select Base in form of 1 dimensional point indix as output;
            /// @tparam _Tselet idx_sequence type  select indices
            /// @tparam _Tshape Base shape type
            template <typename _Tshape, typename _Tselet>
            inline constexpr t_dimension map_shape_2_linear_v = details::map_shape_2_linearT<_Tshape, _Tselet>::value;

            /// @brief use _Tselet as indices to select Base in form of 1 dimensional point indix as output;
            /// @tparam _Tindices idx_sequence type  select indices
            /// @tparam _Tshape Base shape type
            template <typename _Tshape, t_dimension... _Tindices>
            inline constexpr t_dimension map_indices_2_linear_v = map_shape_2_linear_v<_Tshape, shape<_Tindices...>>;

            template <typename _Tshape, t_dimension K>
            using map_linear_2_shape_t = details::map_linear_2_shapeT<_Tshape, K>::type;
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