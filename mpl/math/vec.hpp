#ifndef PIE_GEOMETRY_MPL_MATH_VEC_HPP
#define PIE_GEOMETRY_MPL_MATH_VEC_HPP

#include "mpl/virtual_primary_template.hpp"
#include "mpl/concept.hpp"
#include "mpl/shape.hpp"
#include "mpl/vec.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace math
        {
            namespace details
            {
                template <typename Coords_Type0, typename Coords_Type1, std::size_t N>
                struct _dot_product
                {
                    using result_type = std::common_type_t<Coords_Type0, Coords_Type1>;
                    template<typename T0, typename T1>
                    inline static constexpr result_type result(const T0 &t0, const T1 &t1)
                    {
                        return get<N>(t0) * get<N>(t1) + _dot_product<Coords_Type0, Coords_Type1, N - 1>::result(t0, t1);
                    }
                };

                template <typename Coords_Type0, typename Coords_Type1>
                struct _dot_product<Coords_Type0, Coords_Type1, 0>
                {
                    using result_type = std::common_type_t<Coords_Type0, Coords_Type1>;
                    template<typename T0, typename T1>
                    inline static constexpr result_type result(const T0 &t0, const T1 &t1)
                    {
                        return get<0>(t0) * get<0>(t1);
                    }
                };

                template<std::size_t Dim>
                struct _cross_product;

                template<>
                struct _cross_product<3>
                {
                    template<typename T0, typename T1>
                    inline static constexpr auto result(const T0 &t0, const T1 &t1)
                    {
                        return T0({get<1>(t0) * get<2>(t1) - get<2>(t0) * get<1>(t1),
                        get<2>(t0) * get<0>(t1) - get<0>(t0) * get<2>(t1),
                        get<0>(t0) * get<1>(t1) - get<1>(t0) * get<0>(t1)});
                    }

                    template<concepts::Arr T0, typename T1>
                    inline static constexpr auto result(const T0 &t0, const T1 &t1)
                    {
                        using compute_type = std::common_type_t<coords_type_t<T0>, coords_type_t<T1>>;
                        using result_type = vec3<compute_type>;
                        return result_type({get<1>(t0) * get<2>(t1) - get<2>(t0) * get<1>(t1),
                        get<2>(t0) * get<0>(t1) - get<0>(t0) * get<2>(t1),
                        get<0>(t0) * get<1>(t1) - get<1>(t0) * get<0>(t1)});
                    }
                };

                template<>
                struct _cross_product<2>
                {
                    template<typename T0, typename T1>
                    inline static constexpr auto result(const T0 &t0, const T1 &t1)
                    {
                        return get<0>(t0) * get<1>(t1) - get<1>(t0) * get<0>(t1);
                    }
                };
                
            } // namespace details

            template <concepts::PieVec T0, concepts::PieVec T1>
            auto dot(const T0 &t0, const T1 &t1)
            {
                return details::_dot_product<coords_type_t<T0>, coords_type_t<T1>,shape_idx::front_t<dimension_t<T0>>::value-1>::result(t0, t1);
            }

            template <concepts::PieVec T0, concepts::PieVec T1>
            auto cross(const T0 &t0, const T1 &t1)
            {
                return details::_cross_product<shape_idx::front_t<dimension_t<T0>>::value>::result(t0,t1);
            }
        } // namespace math

    } // namespace mpl

} // namespace cpie
#endif