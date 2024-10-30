namespace cpie::mpl::alg
{
    namespace details
    {
        template <typename T, concepts::PieMask Tmask, typename BinaryOpF, t_dimension Idx>
        struct accumulate_inplaceT
        {
            using shape = dimension_t<T>;
            using mask_shape = dimension_t<Tmask>;
            using sel = shape_idx::map_linear_2_select_t<shape, Idx>;
            using msel = shape_idx::broadcasting_correspondence_t<mask_shape, shape, sel>;

            inline static constexpr auto result(T &v, BinaryOpF op)
            {
                auto pre_value = accumulate_inplaceT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op);
                auto cur_value = op(get<Idx>(v), pre_value);
                set<Idx>(v, cur_value);
                return cur_value;
            }

            inline static constexpr auto result(T &v, BinaryOpF op, const Tmask &mask)
            {
                auto pre_value = accumulate_inplaceT<T, Tmask, BinaryOpF, Idx - 1>::result(v, op, mask);
                bool is_initialized = std::get<1>(pre_value);

                if (!is_initialized)
                    return std::tuple(get<Idx>(v), get<Idx>(mask));

                if (get<msel>(mask))
                {
                    auto cur_value = op(get<Idx>(v), std::get<0>(pre_value));
                    set<Idx>(v, cur_value);
                    return std::tuple(cur_value, true);
                }
                else
                    return pre_value;
            }
        };

        template <typename T, concepts::PieMask Tmask, typename BinaryOpF>
        struct accumulate_inplaceT<T, Tmask, BinaryOpF, 0>
        {
            inline static constexpr auto result(const T &v, BinaryOpF op, const Tmask &mask)
            {
                return std::tuple(get<0>(v), get<0>(mask));
            }

            inline static constexpr auto result(const T &v, BinaryOpF op)
            {
                return get<0>(v);
            }
        };
    } // namespace details

    template <typename T, typename BinaryOp>
    inline constexpr auto accumulate_inplace(T &v, BinaryOp bop)
    {
        using shape = dimension_t<T>;
        return details::accumulate_inplaceT<T, bool, BinaryOp, shape_idx::prod_v<shape> - 1>::result(v, bop);
    }

    template <template <typename> class BinaryOp, typename T>
    inline constexpr auto accumulate_inplace(T &v)
    {
        using Op = BinaryOp<value_type_t<T>>;
        return accumulate_inplace<T, Op>(v, Op{});
    }
    
} // namespace cpie::mpl::alg
