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

        template <concepts::_PieLrange _TslicesList, typename T>
        _NODISCARD constexpr auto v_slice(T &&v);

        template <concepts::_PieLrange _TslicesList, typename T>
        _NODISCARD constexpr auto x_slice(T &&v);

        template <concepts::PieLrange _TslicesList, typename T>
        _NODISCARD constexpr auto v_Slice(T &&v);

        template <concepts::PieLrange _TslicesList, typename T>
        _NODISCARD constexpr auto x_Slice(T &&v);

        namespace traits
        {
            // using namespace views;
            using views::const_slice_view;
            using views::slice_view;

            CPIE_VIEW_TRAITS_DECLARE_KS_T2(slice_view, T, _TslicesList)

        } // namespace traits

        namespace operators::pipes
        {
            CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(slice, CPIE_MACRO_ARG(concepts::_PieLrange _TslicesList), CPIE_MACRO_ARG(_TslicesList))
            CPIE_MPL_PIPES_DEC_XV_WITH_TARGS(Slice, CPIE_MACRO_ARG(concepts::PieLrange _TslicesList), CPIE_MACRO_ARG(_TslicesList))
        } // namespace operators::pipes

    }
}

#endif // CPIE_MPL_TENSOR_VIEWS_SLICE_VIEW_HXX