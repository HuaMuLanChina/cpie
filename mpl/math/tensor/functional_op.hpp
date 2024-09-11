#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_FUNCTIONAL_OP_HPP

#include "mpl/mpl_common_defines.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace math
        {
            namespace func_op
            {
                namespace binary
                {
                    template <typename _Ty>
                    struct assign
                    {
                        _NODISCARD constexpr _Ty operator()(const _Ty &_Left, const _Ty &_Right) const
                        {
                            return _Right;
                        }
                    };
                } // namespace binary
            } // namespace func_op
        } // namespace math
    } // namespace mpl
} // namespacegeo

#endif