#ifndef CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSFORMATION_HXX
#define CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSFORMATION_HXX

#include "mpl/shape.hpp"
#include "mpl/slice.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <concepts::PieTensorLike T, typename F>
            class transformation;

            struct make_exp_transformation
            {
                template <typename _TensorLike, typename F>
                constexpr static auto make_view(const _TensorLike &t, F f);
            };
        } // namespace views

        template <concepts::PieTensorLike _TensorLike, typename F>
        constexpr auto x_transform(const _TensorLike &t, F f);

        namespace traits
        {
            using namespace views;

            CPIE_EXP_TRAITS_DECLARE_KS_T2(transformation, _TensorLike, F)
            
        } // namespace traits
    }
}

#endif // CPIE_MPL_TENSOR_VIEWS_EXPRESSIONS_TRANSFORMATION_HXX