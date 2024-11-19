#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "mpl/algorithm/accumulate.hpp"

namespace cpie::mpl::arg
{
    namespace details
    {
        template <typename T, typename CompF, concepts::PieMask Tmask, t_dimension Idx>
        struct argmaxT
        {
            using shape = dimension_t<T>;
            using mask_shape = dimension_t<Tmask>;
            using broad_casting_shape = shape_idx::broadcasting_shape_t<shape, mask_shape>;
            using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
            using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;
            inline static constexpr auto result(const T &v, CompF op, const Tmask &mask)
            {
                auto pre_value = argmaxT<T, CompF, Tmask, Idx - 1>::result(v, op, mask);
                bool is_initialized = std::get<2>(pre_value);

                if (!is_initialized)
                    return std::tuple<t_dimension, value_type_t<T>, bool>(Idx, _get<Idx>(v), _get<msel>(mask));

                if (_get<msel>(mask))
                    return op(_get<Idx>(v), std::get<1>(pre_value)) ? std::tuple<t_dimension, value_type_t<T>, bool>(Idx, _get<Idx>(v), true) : pre_value;
                else
                    return pre_value;
            }

            inline static constexpr auto result(const T &v, CompF op)
            {
                auto pre_value = argmaxT<T, CompF, Tmask, Idx - 1>::result(v, op);
                return op(_get<Idx>(v), std::get<1>(pre_value)) ? std::tuple<t_dimension, value_type_t<T>>(Idx, _get<Idx>(v)) : pre_value;
            }
        };

        template <typename T, typename CompF, concepts::PieMask Tmask>
        struct argmaxT<T, CompF, Tmask, 0>
        {
            using shape = dimension_t<T>;
            inline static constexpr auto result(const T &v, CompF op, const Tmask &mask)
            {
                return std::tuple<t_dimension, value_type_t<T>, bool>(0, _get<0>(v), _get<0>(mask));
            }

            inline static constexpr auto result(const T &v, CompF op)
            {
                return std::tuple<t_dimension, value_type_t<T>>(0, _get<0>(v));
            }
        };

        template <typename T, typename R, typename CompF, concepts::PieMask Tmask, bool keepdims, t_normalized_axis R_AXIS>
        struct argmax_along_axisT
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            using for_shape = shape_idx::nfront_t<shape, R_AXIS>;

            inline static constexpr void apply(const T &v, const Tmask &mask, R &r)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        using slices = views::shape_slc::_lranges_from_idx<shape, i...>;
                        using mapping_shape = shape_idx::pop_nback_t<shape, shape::size() - sizeof...(i)>;
                        using mask_shape = dimension_t<Tmask>;
                        // shape::size() > mask_shape::size() 就对mask做padding，前面补1与shape对齐，否者直接用mask因为get的索引不会outshape
                        using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                        using mapping_mask_shape = shape_idx::pop_nback_t<padding_mask_shape, shape::size() - sizeof...(i)>;
                        using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i...>>;
                        // using mask_slice = views::shape_slc::lranges_from_select<padding_mask_shape, mask_select>;
                        auto s = x_sub<i...>(v);
                        auto rslice = v_sub<i...>(r);
                        auto padding_mask = x_reshape<padding_mask_shape>(mask);
                        auto mslice = x_sub<mask_select>(padding_mask);
                        argmax_along_axisT<decltype(s), decltype(rslice), CompF, decltype(mslice), keepdims, 0>::apply(s, mslice, rslice);
                    });
            }

            inline static constexpr void apply(const T &v, R &r)
            {
                utls::for_shape_i<for_shape>(
                    [&](auto... i)
                    {
                        using slices = views::shape_slc::_lranges_from_idx<shape, i...>;
                        auto s = x_sub<i...>(v);
                        auto rslice = v_sub<i...>(r);
                        argmax_along_axisT<decltype(s), decltype(rslice), CompF, bool, keepdims, 0>::apply(s, rslice);
                    });
            }
        };

        template <typename T, typename R, typename CompF, concepts::PieMask Tmask, bool keepdims>
        struct argmax_along_axisT<T, R, CompF, Tmask, keepdims, 0>
        {
            using shape = dimension_t<T>;
            using result_shape = dimension_t<R>;
            using mask_shape = dimension_t<Tmask>;
            using compute_shape = shape_idx::pop_front_t<shape>;

            inline static constexpr void apply(const T &v, const Tmask &mask, R &r)
            {
                if constexpr (shape::size() == 1)
                {
                    auto argmax = std::get<0>(argmaxT<T, CompF, Tmask, shape_idx::prod_v<shape> - 1>::result(v, CompF{}, mask));
                    _set<0>(r, argmax);
                }
                else if constexpr (shape::size() == mask_shape::size())
                {
                    utls::for_shape_i<compute_shape>(
                        [&](auto... i) //[=] cap by value will make r to const R
                        {
                            using sel = std::conditional_t<keepdims, shape_idx::select<0, i...>, shape_idx::select<i...>>;
                            using slices = views::shape_slc::_lranges<views::shape_slc::_lrange0, views::shape_slc::_lrange1<i>...>;
                            using mapping_shape = shape_idx::pop_front_t<shape>;
                            using mapping_mask_shape = shape_idx::pop_front_t<mask_shape>;
                            using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i...>>;
                            using mask_slice = views::shape_slc::_lranges_from_select_r<mask_shape, mask_select>;
                            auto s = _x_slice<slices>(v);
                            auto m_slice = _x_slice<mask_slice>(mask);
                            auto argmax = std::get<0>(argmaxT<decltype(s), CompF, decltype(m_slice), shape_idx::front_t<shape>::value - 1>::result(s, CompF{}, m_slice));
                            cpie::mpl::_set<sel>(r, argmax);
                        });
                }
                else
                {
                    // AXIS lrange0 correspones mask must use reshape to select
                    utls::for_shape_i<compute_shape>(
                        [&](auto... i) //[=] cap by value will make r to const R
                        {
                            using sel = std::conditional_t<keepdims, shape_idx::select<0, i...>, shape_idx::select<i...>>;
                            using slices = views::shape_slc::_lranges<views::shape_slc::_lrange0, views::shape_slc::_lrange1<i>...>;
                            using mapping_shape = shape_idx::pop_front_t<shape>;
                            // // shape::size() > mask_shape::size() 就对mask做padding，前面补1与shape对齐，否者直接用mask因为get的索引不会outshape
                            using padding_mask_shape = typename std::conditional_t<(shape::size() > mask_shape::size()), shape_idx::details::alignr_paddingT<shape, mask_shape>, dimension<Tmask>>::type;
                            using mapping_mask_shape = shape_idx::pop_nfront_t<padding_mask_shape, padding_mask_shape::size() - sizeof...(i)>;
                            using mask_select = shape_idx::broadcasting_correspondence_t<mapping_mask_shape, mapping_shape, shape_idx::select<i...>>;
                            using mask_slice = views::shape_slc::_lranges_from_select_r<padding_mask_shape, mask_select>;
                            auto s = _x_slice<slices>(v);
                            auto padding_mask = x_reshape<padding_mask_shape>(mask);
                            auto m_slice = _x_slice<mask_slice>(padding_mask);
                            auto argmax = std::get<0>(argmaxT<decltype(s), CompF, decltype(m_slice), shape_idx::front_t<shape>::value - 1>::result(s, CompF{}, m_slice));
                            // static_assert(!std::is_const_v<decltype(r)>);
                            _set<sel>(r, argmax);
                        });
                }
            }

            inline static constexpr void apply(const T &v, R &r)
            {
                if constexpr (shape::size() == 1)
                {
                    auto argmax = std::get<0>(argmaxT<T, CompF, bool, shape_idx::prod_v<shape> - 1>::result(v, CompF{}));
                    _set<0>(r, argmax);
                }
                else
                    utls::for_shape_i<compute_shape>(
                        [&](auto... i)
                        {
                            using sel = std::conditional_t<keepdims, shape_idx::select<0, i...>, shape_idx::select<i...>>;
                            using slices = views::shape_slc::_lranges<views::shape_slc::_lrange0, views::shape_slc::_lrange1<i>...>;
                            auto s = _x_slice<slices>(v);
                            auto argmax = std::get<0>(argmaxT<decltype(s), CompF, bool, shape_idx::front_t<shape>::value - 1>::result(s, CompF{}));
                            _set<sel>(r, argmax);
                        });
            }
        };
    } // namespace details

#pragma region max

    template <typename T>
    _NODISCARD inline constexpr auto argmax(const T &v)
    {
        using Op = functional::binary::greater<value_type_t<T>>;
        using shape = dimension_t<T>;
        auto x = details::argmaxT<T, Op, bool, shape_idx::prod_v<shape> - 1>::result(v, Op{});
        return std::get<0>(x);
    };

    template <t_axis AXIS, bool keepdims, typename T>
    _NODISCARD inline constexpr auto argmax(const T &v)
    {
        using result_shape = argmax_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<t_dimension, result_shape>;
        using Op = functional::binary::greater<value_type_t<T>>;
        result_type r;
        details::argmax_along_axisT<T, result_type, Op, bool, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r);
        return result_type{r};
    };

    template <t_axis AXIS, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Argmax(const T &v, Result &r)
    {
        using Op = functional::binary::greater<value_type_t<T>>;
        details::argmax_along_axisT<T, Result, Op, bool, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r);
    };

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask)
    {
        using Op = functional::binary::greater<value_type_t<T>>;
        using shape = dimension_t<T>;
        auto x = details::argmaxT<T, Op, Tmask, shape_idx::prod_v<shape> - 1>::result(v, Op{}, mask);
        return std::get<0>(x);
    };

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmax_m(const T &v, const Tmask &mask)
    {
        using result_shape = argmax_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<t_dimension, result_shape>;
        using Op = functional::binary::greater<value_type_t<T>>;
        result_type r;
        details::argmax_along_axisT<T, result_type, Op, Tmask, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, mask, r);
        return result_type{r};
    };

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Argmax_m(const T &v, Result &r, const Tmask &mask)
    {
        using Op = functional::binary::greater<value_type_t<T>>;
        details::argmax_along_axisT<T, Result, Op, Tmask, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, mask, r);
    };
#pragma endregion max
#pragma region min
    template <typename T>
    _NODISCARD inline constexpr auto argmin(const T &v)
    {
        using Op = functional::binary::less<value_type_t<T>>;
        using shape = dimension_t<T>;
        auto x = details::argmaxT<T, Op, bool, shape_idx::prod_v<shape> - 1>::result(v, Op{});
        return std::get<0>(x);
    };

    template <t_axis AXIS, bool keepdims, typename T>
    _NODISCARD inline constexpr auto argmin(const T &v)
    {
        using result_shape = argmax_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<t_dimension, result_shape>;
        using Op = functional::binary::less<value_type_t<T>>;
        result_type r;
        details::argmax_along_axisT<T, result_type, Op, bool, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r);
        return result_type{r};
    };

    template <t_axis AXIS, bool keepdims, typename T, typename Result>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
    inline constexpr void Argmin(const T &v, Result &r)
    {
        using Op = functional::binary::less<value_type_t<T>>;
        details::argmax_along_axisT<T, Result, Op, bool, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, r);
    };

    template <typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmin_m(const T &v, const Tmask &mask)
    {
        using Op = functional::binary::less<value_type_t<T>>;
        using shape = dimension_t<T>;
        auto x = details::argmaxT<T, Op, Tmask, shape_idx::prod_v<shape> - 1>::result(v, Op{}, mask);
        return std::get<0>(x);
    };

    template <t_axis AXIS, bool keepdims, typename T, concepts::PieMask Tmask>
        requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    _NODISCARD inline constexpr auto argmin_m(const T &v, const Tmask &mask)
    {
        using result_shape = argmax_result_shape_t<T, AXIS, keepdims>;
        using result_type = cpie::mpl::tensor<t_dimension, result_shape>;
        using Op = functional::binary::less<value_type_t<T>>;
        result_type r;
        details::argmax_along_axisT<T, result_type, Op, Tmask, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, mask, r);
        return result_type{r};
    };

    template <t_axis AXIS, bool keepdims, typename T, typename Result, concepts::PieMask Tmask>
        requires(std::is_same_v<argmax_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                 shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
    inline constexpr void Argmin_m(const T &v, Result &r, const Tmask &mask)
    {
        using Op = functional::binary::less<value_type_t<T>>;
        details::argmax_along_axisT<T, Result, Op, Tmask, keepdims, shape_idx::axis_v<dimension_t<T>,AXIS>>::apply(v, mask, r);
    };
#pragma endregion min
} // namespace cpie::mpl::alg