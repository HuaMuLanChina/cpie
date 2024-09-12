#ifndef PIE_GEOMETRY_MPL_REPR_HPP
#define PIE_GEOMETRY_MPL_REPR_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            /*
                Dimension of point
            */
            template <typename T>
            struct repr
            {
            };
        }

        template <typename T>
        struct repr : traits::repr<std::remove_cvref_t<T>>
        {
        };
    }
}
#endif