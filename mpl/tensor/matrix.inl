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
                    static constexpr bool value = std::is_same_v<back_t<_Tsl>, nth_t<_Tsr, _Tsr::size() - 2>>;
                };

                template <typename _Tsl, t_dimension Idx>
                struct is_shape_can_do_matrix_multT<_Tsl, shape_idx::shape<Idx>>
                {
                    static constexpr bool value = back_t<_Tsl>::value == Idx;
                };

                template <typename _Tsl, t_dimension Idx0, t_dimension Idx1>
                struct is_shape_can_do_matrix_multT<_Tsl, shape_idx::shape<Idx0, Idx1>>
                {
                    static constexpr bool value = back_t<_Tsl>::value == Idx0;
                };

                template <typename _Tsl, typename _Tsr>
                struct result_shape_of_matrix_multiplyT;

                template <t_dimension Idxl, t_dimension Idxr>
                struct result_shape_of_matrix_multiplyT<shape_idx::shape<Idxl>, shape_idx::shape<Idxr>>
                {
                    using type = shape_idx::shape<1>;
                };

                template <typename _Tsl, t_dimension Idxr>
                struct result_shape_of_matrix_multiplyT<_Tsl, shape_idx::shape<Idxr>>
                {
                    using type = idx_seq::pop_back_t<_Tsl>;
                };

                template <t_dimension Idxl, typename _Tsr>
                struct result_shape_of_matrix_multiplyT<shape_idx::shape<Idxl>, _Tsr>
                {
                    using type = idx_seq::pop_front_t<_Tsr>;
                };

                template <t_dimension Idx0l, t_dimension Idx1l, t_dimension Idx0r, t_dimension Idx1r>
                struct result_shape_of_matrix_multiplyT<shape_idx::shape<Idx0l, Idx1l>,shape_idx::shape<Idx0r, Idx1r>>
                {
                    using type = shape_idx::shape<Idx0l, Idx1r>;
                };

                template <typename _Tsl, typename _Tsr>
                struct result_shape_of_matrix_multiplyT
                {
                    using _lfront = shape_idx::pop_nback_t<_Tsl, 2>;
                    using _rfront = shape_idx::pop_nback_t<_Tsr, 2>;
                    using _front = shape_idx::broadcasting_shape_t<_lfront, _rfront>;
                    using _back = result_shape_of_matrix_multiplyT<shape_idx::nback_t<_Tsl, 2>, shape_idx::nback_t<_Tsr, 2>>::type;
                    using type = concatenate_t<_front, _back>;
                };
            } // namespace details
        } // namespace shape_idx
    } // namespace mpl
} // namespace cpie