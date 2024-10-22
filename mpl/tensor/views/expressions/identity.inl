#include "mpl/shape.hpp"
#include "mpl/utls/shape_format.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    // namespace views
    // {
    //     template <typename Data_Type, typename _Tshape>
    //     class identity
    //     {
    //     public:
    //         using value_type = decltype(std::declval<_BinaryOp>()(std::declval<value_type_t<_TensorLike0>>(), std::declval<value_type_t<_TensorLike1>>()));
    //         using shape = shape_idx::broadcasting_shape_t<shape0, shape1>;

    //         constexpr explicit identity()
    //         {
    //         }

    //         /// @brief Get a coordinate
    //         /// @tparam K coordinate to get
    //         /// @return the coordinate
    //         template <t_dimension K>
    //         constexpr value_type get() const
    //         {
    //             return _op(cpie::mpl::get<sel0>(_oprand0), cpie::mpl::get<sel1>(_oprand1));
    //         }

    //         /// @brief Get a coordinate
    //         /// @tparam K coordinate to get
    //         /// @return the coordinate
    //         template <t_dimension... K>
    //             requires(shape::size() == sizeof...(K)) && (shape::size() > 1)
    //         constexpr value_type get() const
    //         {
    //             return _op(cpie::mpl::get<sel0>(_oprand0), cpie::mpl::get<sel1>(_oprand1));
    //         }
    //     };

    //     template <typename Data_Type, typename _Tshape>
    //     constexpr auto make_exp_identity::make_view() {};
    // } // namespace views

    // template <typename Data_Type, typename _Tshape>
    // constexpr auto x_identity();

    namespace traits
    {
    } // namespace traits

} // namespace cpie::mpl