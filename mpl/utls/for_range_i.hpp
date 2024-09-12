#ifndef PIE_GEOMETRY_MPL_UTLS_FOR_RANGE_I_HPP
#define PIE_GEOMETRY_MPL_UTLS_FOR_RANGE_I_HPP

#include <cstddef> //size_t
#include <functional>

namespace cpie
{
    namespace mpl
    {
        namespace utls
        {
            namespace details
            {
                template <size_t Start, size_t End>
                struct for_each_i
                {
                    template <typename F>
                    constexpr static inline void apply(F f)
                    {
                        f(std::integral_constant<size_t, Start>());
                        // std::cout << "start:" << Start << ":"; 
                        for_each_i<Start + 1, End>::apply(f);
                    }
                };

                template <size_t End>
                struct for_each_i<End,End>
                {
                    template <typename F>
                    constexpr static inline void apply(F f)
                    {
                    }
                };
            } // namespace details

            template <size_t I, typename F>
            constexpr inline void for_range_i(F f)
            {
                details::for_each_i<0, I>::template apply(f);
            }

            template <size_t S,size_t E, typename F>
            constexpr inline void for_range_i(F f)
            {
                details::for_each_i<S, E>::template apply(f);
            }
        } // namespace utls
    } // namespace mpl
} // namespace cpie

#endif