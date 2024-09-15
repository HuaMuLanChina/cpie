#ifndef CPIE_MPL_ITER_HPP
#define CPIE_MPL_ITER_HPP

#include <iterator>
#include <compare>
#include "virtual_primary_template.hpp"
#include "shape.hpp"
#include "slice.hpp"

namespace cpie
{
    namespace mpl
    {
        template <typename _Tshape_object, typename _Tslice>
        struct sliced_shape_iter;

        // namespace traits
        // {
        //     template <typename T>
        //     struct iterator
        //     {
        //     };
        // } // namespace traits

        // namespace dispatch
        // {
        //     template <typename tag, typename T>
        //     struct iterator
        //     {
        //         using _pointT = data_type<Tag, T>::type;
        //         using type = iterator<traits::point_tag, _pointT>::type;
        //     };

        //     template <typename T>
        //     struct iterator<traits::point_tag, T>
        //     {
        //     };

        //     template <typename T>
        //     struct iterator<traits::tensor_tag, T>
        //     {
        //     };

        // } // namespace dispatch

        // template <typename T>
        // struct iterator : public dispatch::iterator<tag_t<T>, T>
        // {
        // };
    }
}

#include "iter.inl"

#endif