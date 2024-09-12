#ifndef PIE_GEOMETRY_MPL_MATH_TENSOR_BROADCASTING_HPP
#define PIE_GEOMETRY_MPL_MATH_TENSOR_BROADCASTING_HPP

#include <type_traits>
#include "mpl/virtual_primary_template.hpp"
#include "mpl/shape.hpp"
#include "mpl/idx_sequence.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace math
        {
            namespace details
            {
                // 213->2,3->1,2,3
                template <std::size_t Ioutter, std::size_t Iinner, std::size_t Istride>
                struct _double_loopT
                {
                    static constexpr std::size_t _i = Ioutter * Istride + Iinner;
                    template <typename _Op, typename T0, typename T1>
                    inline static constexpr void apply(T0 &p, const T1 &v)
                    {
                        set<_i>(p, _Op{}(get<_i>(p), get<Iinner>(v)));
                        // std::cout << _i << ":" << Iinner << std::endl;
                        _double_loopT<Ioutter, Iinner - 1, Istride>::apply<_Op>(p, v);
                    }
                };

                template <std::size_t Ioutter, std::size_t Istride>
                struct _double_loopT<Ioutter, 0, Istride>
                {
                    static constexpr std::size_t _i = Ioutter * Istride;
                    template <typename _Op, typename T0, typename T1>
                    inline static constexpr void apply(T0 &p, const T1 &v)
                    {
                        set<_i>(p, _Op{}(get<_i>(p), get<0>(v)));
                        // std::cout << _i << ":" << 0 << std::endl;
                        _double_loopT<Ioutter - 1, Istride - 1, Istride>::apply<_Op>(p, v);
                    }
                };

                template <std::size_t Istride>
                struct _double_loopT<0, 0, Istride>
                {
                    template <typename _Op, typename T0, typename T1>
                    inline static constexpr void apply(T0 &p, const T1 &v)
                    {
                        set<0>(p, _Op{}(get<0>(p), get<0>(v)));
                        // std::cout << 0 << ":" << 0 << std::endl;
                    }
                };

                template <typename BinaryPred, typename Tdiff, typename Tshape, typename T0, typename T1>
                inline void _shape_broadcasting_foreach(T0 &p, const T1 &v)
                {
                    static constexpr std::size_t outer = shape_idx::prod_v<Tdiff>;
                    static constexpr std::size_t inner = shape_idx::prod_v<Tshape>;
                    _double_loopT<outer - 1, inner - 1, inner>::apply<BinaryPred>(p, v);
                }

                /*!
                \brief _diff_shape  shape 去掉 被broadcasting的shape后的shape
                \ingroup tensor
                \tparam _S0 
                \tparam _S1
                */
                template <typename _S0, typename _S1>
                struct _diff_shape
                {
                    using type = shape_idx::pop_nback_t<_S0, _S0::size() - _S1::size()>;
                };

                /*!
                \brief _diff_shape  相同的shape时 返回shape<1>
                \ingroup tensor
                \tparam _S0 
                \tparam _S0
                */
                template <typename _S0>
                struct _diff_shape<_S0, _S0>
                {
                    using type = shape_idx::shape<1>;
                };

                /*!
                \brief _diff_shape  都是shape<1>时 返回shape<1>
                \ingroup tensor
                \tparam _S0 
                \tparam _S0
                */
                template <>
                struct _diff_shape<shape_idx::shape<1>, shape_idx::shape<1>>
                {
                    using type = shape_idx::shape<1>;
                };
                
                /*!
                \brief _diff_shape  被broadcasting的shape时shape<1> 返回shape<1>
                \ingroup tensor
                */
                template <typename _S0>
                struct _diff_shape<_S0, shape_idx::shape<1>>
                {
                    using type = _S0;
                };
            } // namespace details

            template <template <typename> class BinaryPred, typename T0, typename T1>
            inline constexpr void inplace_shape_broadcasting_op(T0 &p, const T1 &v)
            {
                using shape = dimension<T0>::type;
                using casting_shape = dimension<T1>::type;
                // using diff = shape_idx::pop_nback_t<shape, shape::size() - casting_shape::size()>;
                using diff = details::_diff_shape<shape, casting_shape>::type;
                using compute_type = std::common_type_t<coords_type_t<T0>, coords_type_t<T1>>;
                using pred = BinaryPred<compute_type>;
                details::_shape_broadcasting_foreach<pred, diff, casting_shape>(p, v);
            };
        } // namespace math
    }
} // namespace cpie

#endif