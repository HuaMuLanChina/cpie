#ifndef PIE_GEOMETRY_MPL_RESHAPE_HPP
#define PIE_GEOMETRY_MPL_RESHAPE_HPP

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            /*
                Dimension of point
            */
            template <typename T, typename NewShape>
            struct reshape
            {
                PIE_GEOMETRY_MPL_NO_INIT(T)
            };
        }

        template <typename T, typename NewShape>
        struct reshape : traits::reshape<std::remove_cvref_t<T>, NewShape>
        {
        };

        template <typename T, typename NewShape>
        using reshape_t = reshape<T, NewShape>::type;
    }
}
#endif