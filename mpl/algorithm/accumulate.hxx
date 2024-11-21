#ifndef CPIE_MPL_ALGORITHM_ACCUMULATE_HXX
#define CPIE_MPL_ALGORITHM_ACCUMULATE_HXX

#include "mpl/common_defines.hxx"
#include "mpl/virtual_primary_template.hxx"
#include "mpl/core/shape.hxx"

namespace cpie
{
    namespace mpl
    {
        namespace alg
        {
            namespace details
            {
                template <typename T, t_axis AXIS, bool keepdims = false>
                struct accumulate_result_shapeT;
            } // namespace details

            template <typename T, t_axis AXIS, bool keepdims = false>
            using accumulate_result_shape_t = details::accumulate_result_shapeT<T, shape_idx::axis_v<dimension_t<T>,AXIS>, keepdims>::type;

            /*
            shape_idx::is_covered_v<result_shape, initial_shape> && shape_idx::is_shape_broadcasting_v<result_shape, initial_shape>
            is for inplace_shape_broadcasting_op<functional::binary::assign>(r, initial);
            */

            template <typename T, typename BinaryOp>
            _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop);

            template <template <typename> class BinaryOp, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v);

            template <typename T, typename BinaryOp>
            _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop, value_type_t<T> initial);

            template <template <typename> class BinaryOp, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v, value_type_t<T> initial);

            //---------------------------------------------------------------------------------------------

            template <typename T, typename BinaryOp>
            inline constexpr auto accumulate_inplace(T &v, BinaryOp bop);

            template <template <typename> class BinaryOp, typename T>
            inline constexpr auto accumulate_inplace(T &v);

            template <typename T, typename BinaryOp>
            inline constexpr auto accumulate_inplace(T &v, BinaryOp bop, value_type_t<T> initial);

            template <template <typename> class BinaryOp, typename T>
            inline constexpr auto accumulate_inplace(T &v, value_type_t<T> initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, typename BinaryOp>
            _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T>
            _NODISCARD inline constexpr auto accumulate(const T &v);

            template <t_axis AXIS, bool keepdims = false, typename T, typename BinaryOp, typename I = float>
                requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            _NODISCARD inline constexpr auto accumulate(const T &v, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename I = float>
                requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            _NODISCARD inline constexpr auto accumulate(const T &v, const I &initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, typename BinaryOp>
            inline constexpr auto accumulate_inplace(T &v, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T>
            inline constexpr auto accumulate_inplace(T &v);

            template <t_axis AXIS, bool keepdims = false, typename T, typename BinaryOp, typename I = float>
                requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            inline constexpr auto accumulate_inplace(T &v, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename I = float>
                requires(shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            inline constexpr auto accumulate_inplace(T &v, const I &initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, typename BinaryOp>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
            inline constexpr void Accumulate(const T &v, Result &r);

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, typename BinaryOp, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate(const T &v, Result &r, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate(const T &v, Result &r, const I &initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, typename BinaryOp>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
            inline constexpr void Accumulate_inplace(T &v, Result &r, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>>)
            inline constexpr void Accumulate_inplace(T &v, Result &r);

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, typename BinaryOp, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate_inplace(T &v, Result &r, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate_inplace(T &v, Result &r, const I &initial);

            //---------------------------------------------------------------------------------------------

            template <typename T, concepts::PieMask Tmask, typename BinaryOp>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop);

            template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask);

            template <typename T, concepts::PieMask Tmask, typename BinaryOp>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop, value_type_t<T> initial);

            template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, value_type_t<T> initial);

            //---------------------------------------------------------------------------------------------

            template <typename T, concepts::PieMask Tmask, typename BinaryOp>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop);

            template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask);

            template <typename T, concepts::PieMask Tmask, typename BinaryOp>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop, value_type_t<T> initial);

            template <template <typename> class BinaryOp, typename T, concepts::PieMask Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>) // 多轴dimension_t<T>::size()>1还是需要broadcasting
            inline constexpr void accumulate_m_inplace(T &v, const Tmask &mask, value_type_t<T> initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask, typename BinaryOp>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, concepts::PieMask Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask);

            template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask, typename BinaryOp, typename I = float>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, concepts::PieMask Tmask, typename I = float>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            _NODISCARD inline constexpr auto accumulate_m(const T &v, const Tmask &mask, const I &initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask, typename BinaryOp>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, concepts::PieMask Tmask>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask);

            template <t_axis AXIS, bool keepdims = false, typename T, concepts::PieMask Tmask, typename BinaryOp, typename I = float>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, concepts::PieMask Tmask, typename I = float>
                requires(shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<I>>)
            inline constexpr auto accumulate_m_inplace(T &v, const Tmask &mask, const I &initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask);

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate_m(const T &v, Result &r, const Tmask &mask, const I &initial);

            //---------------------------------------------------------------------------------------------

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask, BinaryOp bop);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>>)
            inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask);

            template <t_axis AXIS, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename BinaryOp, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask, BinaryOp bop, const I &initial);

            template <t_axis AXIS, template <typename> class BinaryOp, bool keepdims = false, typename T, typename Result, concepts::PieMask Tmask, typename I = float>
                requires(std::is_same_v<accumulate_result_shape_t<T, AXIS, keepdims>, dimension_t<Result>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<T>, dimension_t<Tmask>> &&
                         shape_idx::is_covered_v<dimension_t<Result>, dimension_t<I>> &&
                         shape_idx::is_shape_broadcasting_v<dimension_t<Result>, dimension_t<I>>)
            inline constexpr void Accumulate_m_inplace(T &v, Result &r, const Tmask &mask, const I &initial);

        }
    }
}

#endif