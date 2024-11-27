#ifndef CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX
#define CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX

#include "mpl/core/shape.hpp"
#include "mpl/virtual_primary_template.hpp"
#include "mpl/tensor/TENSOR_DECLARE.HXX"
#include "mpl/OPERATOR_PIPES.HXX"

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

        } // namespace views

        template <concepts::_PieLrange _TslicesList, concepts::PieTensorLike _TensorLike>
        _NODISCARD constexpr auto v_slice(_TensorLike &v);

        template <concepts::_PieLrange _TslicesList, concepts::PieTensorLike _TensorLike>
        _NODISCARD constexpr auto x_slice(const _TensorLike &v);

        template <concepts::PieLrange _TslicesList, concepts::PieTensorLike _TensorLike>
        _NODISCARD constexpr auto v_Slice(_TensorLike &v);

        template <concepts::PieLrange _TslicesList, concepts::PieTensorLike _TensorLike>
        _NODISCARD constexpr auto x_Slice(const _TensorLike &v);

        namespace traits
        {
            // using namespace views;
            using views::const_slice_view;
            using views::slice_view;

            CPIE_VIEW_TRAITS_DECLARE_KS_T2(slice_view, _TensorLike, _TslicesList)

        } // namespace traits

        namespace operators::pipes
        {
            CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(slice, CPIE_MACRO_ARG(concepts::_PieLrange _TslicesList), CPIE_MACRO_ARG(_TslicesList))
            CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(Slice, CPIE_MACRO_ARG(concepts::PieLrange _TslicesList), CPIE_MACRO_ARG(_TslicesList))
        } // namespace operators::pipes

    }
}

#endif // CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX