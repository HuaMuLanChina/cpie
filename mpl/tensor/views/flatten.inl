#include "VIEW_DEFINATION.HXX"

namespace cpie::mpl
{
    namespace views
    {
        /*!
        \brief flatten
        \details flatten have same linear address with source tensor like data T
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <concepts::PieTensorLike T>
        class flatten_view
        {
        public:
            using refer_type = std::conditional_t<concepts::PieView<T>, T, std::add_lvalue_reference_t<T>>;
            using value_type = value_type_t<T>;
            using shape = shape_idx::shape<shape_idx::prod_v<dimension_t<T>>>;
            constexpr explicit flatten_view(refer_type v) : _ref{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                return cpie::mpl::get<K>(_ref);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                cpie::mpl::set<K>(_ref, v);
            }

        private:
            refer_type _ref;
        };

        /*!
        \brief const_flatten only for read
        \details flatten have same linear address with source tensor like data T
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <concepts::PieTensorLike T>
        class const_flatten_view
        {
            using ref_type = flatten_view<const T>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_flatten_view(const T &v) : _ref(v)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_K_DEFINE(_ref)

        private:
            ref_type _ref;
        };

    } // namespace views

    template <typename T>
    constexpr auto v_flatten(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::flatten_view<NoRefer>(std::forward<T>(v));
    };

    template <typename T>
    constexpr auto x_flatten(T &&v)
    {
        using NoRefer = std::remove_reference_t<T>;
        return views::const_flatten_view<NoRefer>(std::forward<T>(v));
    };

    namespace traits
    {
        // using namespace views;

        template <typename T>
        struct is_bijective<flatten_view<T>> : is_bijective<T>
        {
        };

        template <typename T>
        struct is_bijective<const_flatten_view<T>> : is_bijective<T>
        {
        };

        template <typename T>
        struct is_contiguous<flatten_view<T>> : is_contiguous<T>
        {
        };

        template <typename T>
        struct is_contiguous<const_flatten_view<T>> : is_contiguous<T>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_K_T1(flatten_view, T, flatten)

    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV(flatten)
    } // namespace operators::pipes
}