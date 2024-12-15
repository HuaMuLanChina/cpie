#include "mpl/utls/shape_format.hpp"
#include "mpl/tensor/views/VIEW_DEFINATION.HXX"
namespace cpie
{
    namespace views
    {
        template <concepts::PieTensorLike T, typename AsType>
            requires(std::is_constructible_v<value_type_t<T>, AsType>)
        class astype
        {
        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, std::add_const_t<T>, std::add_lvalue_reference_t<std::add_const_t<T>>>;
            using value_type = AsType;
            using shape = dimension_t<T>;

            constexpr explicit astype(const T &v) : _ref{v}
            {
            }

            constexpr explicit astype(T &&v) : _ref{v}
            {
                static_assert(concepts::PieViewMoveConstructible<T>, "construct expression from temporary. check your expression.");
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_EXP_TENSOR_K_GET_DECLARE
            {
                return static_cast<AsType>(cpie::get<K>(_ref));
            }

            /// @brief Use indices K to select data
            /// @tparam K indices
            /// @return the data at K
            CPIE_EXP_TENSOR_KS_GET_DECLARE
            {
                return static_cast<AsType>(cpie::get<K...>(_ref));
            }

        private:
            refer_type _ref;
        };
    } // namespace views

    template <typename AsType, typename T>
    _NODISCARD constexpr auto x_astype(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::astype<NoRefer, AsType>(std::forward<T>(v));
    }

    namespace traits
    {
        template <typename T, typename AsType>
        struct is_bijective<astype<T, AsType>> : is_bijective<T>
        {
        };

        template <typename T, typename AsType>
        struct trace<astype<T, AsType>>
        {
            using type = T;
        };

        CPIE_EXP_TRAITS_DEFINE_KS_T2(astype, T, AsType, astype)
    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_WITH_TARGS(x_astype, typename AsType, AsType)
    } // namespace operators::pipes
} // namespace cpie