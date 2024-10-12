// #ifndef CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_RESHAPE_HPP
// #define CPIE_MPL_VIRTUAL_PRIMARY_TEMPLATE_RESHAPE_HPP

// namespace cpie
// {
//     namespace mpl
//     {
//         namespace traits
//         {
//             /*
//                 Dimension of point
//             */
//             template <typename T, typename NewShape>
//             struct shape_replacement
//             {
//                 PIE_GEOMETRY_MPL_NO_INIT(T)
//             };
//         }

//         template <typename T, typename NewShape>
//         struct shape_replacement : traits::shape_replacement<std::remove_cvref_t<T>, NewShape>
//         {
//         };

//         template <typename T, typename NewShape>
//         using shape_replacement_t = shape_replacement<T, NewShape>::type;
//     }
// }
// #endif