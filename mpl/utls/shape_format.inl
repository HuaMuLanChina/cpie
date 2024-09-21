#include <cstddef> //size_t
#include <iostream>
#include <string>
#include "mpl/mpl_common_defines.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
// #include "mpl/algorithm/accumulate.hpp"
// #include "mpl/alg.hpp"
#include "mpl/functional.hpp"
#include "for_range_i.hpp"

#ifdef MSVC_ONLY
#include <format>
#endif//MSVC_ONLY

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            namespace details
            {
                // template <concepts::PieShape S>
                template <typename S>
                struct shape_formatT
                {
                    using front = shape_idx::front_t<S>;
                    using backs = shape_idx::pop_front_t<S>;

                    template <typename _Tselect, typename _T>
                    inline constexpr static std::string _print(const _T &v, size_t max_len)
                    {
                        using shape = dimension_t<_T>;
                        std::string empty;
                        utls::for_range_i<front::value>(
                            [&](auto i)
                            {
                                empty += "[";
                                empty += shape_formatT<backs>::template _print<shape_idx::push_back_t<_Tselect, i>>(v, max_len);
                                empty += "]";
                                // empty += std::to_string(backs::size());
                                if constexpr (((backs::size() == 1) && (i != front::value - 1)) || ((backs::size() >= 2) && (i != front::value - 1)))
                                {
                                    empty += "\n";
                                    empty.insert(empty.size(), shape::size() - backs::size(), '+');
                                }
                            });
                        return empty;
                    }
                };

                template <t_dimension Last>
                struct shape_formatT<shape_idx::shape<Last>>
                {
                    template <typename _Tselect, typename _T>
                    inline constexpr static std::string _print(const _T &v, size_t max_len)
                    {
                        std::string empty;
                        utls::for_range_i<Last>(
                            [&](auto i)
                            {
                                if constexpr (i == Last - 1)
                                {
                                    #ifdef MSVC_ONLY
                                    empty += std::format("{:{}}", get<shape_idx::push_back_t<_Tselect, i>>(v), max_len);
                                    #else
                                    empty += std::to_string(get<shape_idx::push_back_t<_Tselect, i>>(v));
                                    #endif//MSVC_ONLY
                                }
                                else
                                {
                                    #ifdef MSVC_ONLY
                                    empty += std::format("{:{}},", get<shape_idx::push_back_t<_Tselect, i>>(v), max_len);
                                    #else
                                    empty += std::to_string(get<shape_idx::push_back_t<_Tselect, i>>(v));
                                    #endif//MSVC_ONLY
                                }
                            });
                        return empty;
                    }
                };

                template <typename _T>
                constexpr std::string _shape_fomat(const _T &v, size_t max_len)
                {
                    std::string empty;
                    using shape = dimension_t<_T>;
                    using front = shape_idx::front_t<shape>;
                    using backs = shape_idx::pop_front_t<shape>;
                    // auto sum = alg::accumulate<alg::func_op::binary::acc_max_format_str_len>(v);
                    empty += "[";
                    utls::for_range_i<front::value>(
                        [&](auto i)
                        {
                            empty += "[";
                            empty += shape_formatT<backs>::template _print<shape_idx::select<i>>(v, max_len);
                            empty += "]";
                            // empty += std::to_string(backs::size());
                            if constexpr (((backs::size() == 1) || (backs::size() >= 2)) && (i != front::value - 1))
                            {
                                // empty += std::to_string(i) + ":" + std::to_string(front::value - 1);
                                empty += "\n";
                                empty.insert(empty.size(), shape::size() - backs::size(), '+');
                            }
                        });
                    empty += "]";
                    return empty;
                }

            } // namespace details

            template <typename _T>
            constexpr std::string shape_format(const _T &v)
            {
                // auto max = cpie::mpl::alg::accumulate<functional::binary::acc_max_format_str_len>(v);
                // std::size_t max_len = std::format("{}", max).length();
                // std::size_t max_len = std::to_string(max).length();
                // return details::_shape_fomat(v, max_len);
                return details::_shape_fomat(v, 7);
            }
        } // namespace utls
    } // namespace mpl
} // namespace cpie