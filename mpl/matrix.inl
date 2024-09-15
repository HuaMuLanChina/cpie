namespace cpie
{
    namespace mpl
    {
        namespace shape_idx
        {
            namespace details
            {
                template <typename T>
                struct is_matrixT : std::false_type
                {
                };

                template <t_dimension M, t_dimension N>
                struct is_matrixT<shape<M, N>> : std::true_type
                {
                };

                template <typename _Tsl, typename _Tsr>
                struct is_shape_can_do_matrix_multT
                {
                    static constexpr bool value = std::is_same_v<back_t<_Tsl>, front_t<_Tsr>>;
                };

                template <typename _Tsl, typename _Tsr>
                struct result_shape_of_matrix_multiplyT
                {
                    using type = concatenate_t<idx_seq::pop_back_t<_Tsl>, idx_seq::pop_front_t<_Tsr>>;
                };
            } // namespace details
        } // namespace shape_idx
    } // namespace mpl
} // namespace cpie