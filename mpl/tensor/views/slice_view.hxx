#ifndef CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX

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
            template <concepts::PieTensorLike T, typename _TslicesList>
                requires(dimension_t<T>::size() == _TslicesList::size())
            class slice_view;

            template <concepts::PieTensorLike T, typename _TslicesList>
                requires(dimension_t<T>::size() == _TslicesList::size())
            class const_slice_view;

            struct make_slice
            {
                template <typename _TslicesList, typename _TensorLike>
                constexpr static auto make_view(_TensorLike &t);
            };

            struct make_const_slice
            {
                template <typename _TslicesList, typename _TensorLike>
                constexpr static auto make_view(const _TensorLike &t);
            };
        } // namespace views

        template <typename _TslicesList, concepts::PieTensorLike _TensorLike>
        constexpr auto v_slice(_TensorLike &v);

        template <typename _TslicesList, concepts::PieTensorLike _TensorLike>
        constexpr auto cv_slice(const _TensorLike &v);

        namespace traits
        {
            // using namespace views;
            using views::slice_view;
            using views::const_slice_view;

            CPIE_VIEW_TRAITS_DECLARE_KS_T2(slice_view,_TensorLike,_TslicesList)

        } // namespace traits
    }
}

#endif // CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX