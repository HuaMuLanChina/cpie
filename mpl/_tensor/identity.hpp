#ifndef PIE_GEOMETRY_MLP_TENSOR_IDENTITY_HPP
#define PIE_GEOMETRY_MLP_TENSOR_IDENTITY_HPP

#include "mpl/mpl_common_defines.hpp"
#include "virtual_primary_template.hpp"
// #include "tensor.hpp"
#include "mpl/shape.hpp"
#include "mpl/utls/for_range_i.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace details
        {
            template <typename Coords_Type, t_dimension D, t_dimension rank, typename Coords_Sys>
            struct _identity
            {
                using type = tensor<Coords_Type, shape_idx::repeat_t<D, rank>, Coords_Sys>;

                inline static constexpr type get(Coords_Type &v)
                {
                    type result{};
                    utls::for_range_i<D>(
                        [&](auto i)
                        {
                            // std::cout << type_name<shape_idx::repeat_t<i,rank>> << std::endl;
                            set<shape_idx::repeat_t<i, rank>>(result, v);
                        });
                    return type{result};
                }
            };
        } // namespace details

        /*!
        \brief tensor identity
        \ingroup geometry
        \tparam D 维数
        \tparam rank=2 默认2轴为矩阵 identity矩阵
        \tparam Coords_Type 数据类型
        \tparam Coords_Sys 坐标类型 example cs::cartesian
        */
        template <t_dimension D, t_dimension rank = 2, typename Coords_Type, typename Coords_Sys = cs::cartesian>
        constexpr auto identity(Coords_Type value = 1.0f)
        {
            return details::_identity<Coords_Type, D, rank, Coords_Sys>::get(value);
        }
    }
}

#endif