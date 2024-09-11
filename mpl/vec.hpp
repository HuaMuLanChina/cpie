#ifndef PIE_GEOMETRY_MLP_VEC_HPP
#define PIE_GEOMETRY_MLP_VEC_HPP

#include "virtual_primary_template.hpp"
#include "tensor.hpp"

namespace cpie
{
    namespace mpl
    {
        template <typename Coords_Type, t_dimension D, typename Coords_Sys = cs::cartesian>
        using vec = tensor<Coords_Type, shape_idx::shape<D>, Coords_Sys>;

        template <typename Coords_Type, typename Coords_Sys = cs::cartesian>
        using vec4 = vec<Coords_Type, 4, Coords_Sys>;

        using vec4f = vec4<float>;
        using vec4d = vec4<double>;
        using vec4i = vec4<int>;

        template <typename Coords_Type, typename Coords_Sys = cs::cartesian>
        using vec3 = vec<Coords_Type, 3, Coords_Sys>;

        using vec3f = vec3<float>;
        using vec3d = vec3<double>;
        using vec3i = vec3<int>;

        template <typename Coords_Type, typename Coords_Sys = cs::cartesian>
        using vec2 = vec<Coords_Type, 2, Coords_Sys>;

        using vec2f = vec2<float>;
        using vec2d = vec2<double>;
        using vec2i = vec2<int>;

        namespace shape_idx
        {
            namespace details
            {
                 template <typename T>
                struct is_vectorT : std::false_type
                {
                };

                template <t_dimension Dim>
                // requires shape_requires::gt_than<Dim, 1>::value
                struct is_vectorT<shape_idx::shape<Dim>> : std::true_type
                {
                };
            }

            template <typename _Tshape>
            inline constexpr bool is_vector_v = details::is_vectorT<_Tshape>::value;
        } // namespace shape_idx
        


        namespace concepts
        {
            template<typename T>
            concept PieVec = shape_idx::is_vector_v<dimension_t<T>>;

            template<typename T>
            concept PieVec4 = std::is_same_v<dimension_t<T>, shape_idx::shape<4>>;

            template<typename T>
            concept PieVec3 = std::is_same_v<dimension_t<T>, shape_idx::shape<3>>;

            template<typename T>
            concept PieVec2 = std::is_same_v<dimension_t<T>, shape_idx::shape<2>>;
        }

    } // namespace mpl
} // namespace cpie

#endif