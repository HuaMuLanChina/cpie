namespace cpie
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

            // shape<Idx0l,D> @ shape<D,Idx1r> = shape<Idx0l,Idx1r>
            // 2,2=2
            template <t_dimension Idxl, t_dimension D, t_dimension Idxr>
            struct result_shape_of_matrix_multiplyT<shape_idx::shape<Idxl, D>, shape_idx::shape<D, Idxr>>
            {
                using type = shape_idx::shape<Idxl, Idxr>;
            };

            // vec dot
            // 1,1=1
            template <t_dimension D>
            struct result_shape_of_matrix_multiplyT<shape_idx::shape<D>, shape_idx::shape<D>>
            {
                using type = shape_idx::shape<1>;
            };

            // N,1=N
            template <typename _Tsl, t_dimension D>
                requires(_Tsl::size() > 2)
            struct result_shape_of_matrix_multiplyT<_Tsl, shape_idx::shape<D>>
            {
                using type = shape_idx::pop_back_t<_Tsl>;
            };

            // N,2=N
            template <typename _Tsl, t_dimension D, t_dimension Idxr>
                requires(_Tsl::size() > 2)
            struct result_shape_of_matrix_multiplyT<_Tsl, shape_idx::shape<D, Idxr>>
            {
                using type = idx_seq::push_back_t<idx_seq::pop_back_t<_Tsl>, Idxr>;
            };

            // 1,2=1
            // template <t_dimension D, t_dimension Idxr>
            // struct result_shape_of_matrix_multiplyT<shape_idx::shape<D>, shape_idx::shape<D, Idxr>>
            // {
            //     using type = shape_idx::shape<Idxr>;
            // };

            // 1,N=N-1
            template <t_dimension D, typename _Tsr>
                requires(_Tsr::size() > 1)
            struct result_shape_of_matrix_multiplyT<shape_idx::shape<D>, _Tsr>
            {
                using type = shape_idx::remove_nth_t<_Tsr, _Tsr::size() - 2>;
            };

            // 2,1=1
            template <t_dimension Idxl, t_dimension D>
            struct result_shape_of_matrix_multiplyT<shape_idx::shape<Idxl, D>, shape_idx::shape<D>>
            {
                using type = shape_idx::shape<Idxl>;
            };

            // 2,N = N
            template <t_dimension Idxl, t_dimension D, typename _Tsr>
                requires(_Tsr::size() > 1)
            struct result_shape_of_matrix_multiplyT<shape_idx::shape<Idxl, D>, _Tsr>
            {
                using type = shape_idx::set_nth_t<_Tsr, _Tsr::size() - 2, Idxl>;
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
} // namespace cpie