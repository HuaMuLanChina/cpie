#ifndef CPIE_MPL_IDX_HPP
#define CPIE_MPL_IDX_HPP

namespace cpie::mpl::idx
{
    /// @brief used to validating shape indices
    namespace details
    {
        /// @brief Vector Dimension constraint (Dim > N) && (Dim>0)
        /// @tparam Dim Dimension
        /// @tparam N compare to
        template <t_dimension Dim, t_dimension N>
        struct gt_than
        {
            static const bool value = (Dim > N);
        };

        /// @brief Vector Dimension constraint (Dim >= N) && (Dim>0)
        /// @tparam Dim Dimension
        /// @tparam N compare to
        template <t_dimension Dim, t_dimension N>
        struct gteq_than
        {
            static const bool value = (Dim >= N);
        };

        /// @brief Vector Dimension constraint (Dim == N) && (Dim>0)
        /// @tparam Dim Dimension
        /// @tparam N compare to
        template <t_dimension Dim, t_dimension N>
        struct equal
        {
            static const bool value = (Dim == N);
        };

    } /// details
} // namespace cpie::mpl

#endif
