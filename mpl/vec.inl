#include "virtual_primary_template.hpp"
#include "tensor.hpp"

namespace cpie
{
    namespace mpl
    {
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
        } // namespace shape_idx
    } // namespace mpl
} // namespace cpie