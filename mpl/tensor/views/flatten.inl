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
        template <concepts::PieTensorLike _TensorLike>
        class flatten_view
        {
        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = shape_idx::shape<shape_idx::prod_v<dimension_t<_TensorLike>>>;
            constexpr explicit flatten_view(_TensorLike &v) : _value{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            CPIE_VIEW_TENSOR_K_GET_DECLARE
            {
                return cpie::mpl::get<K>(_value);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            CPIE_VIEW_TENSOR_K_SET_DECLARE
            {
                cpie::mpl::set<K>(_value, v);
            }

        private:
            _TensorLike &_value;
        };

        /*!
        \brief const_flatten only for read
        \details flatten have same linear address with source tensor like data T
        \ingroup tensor
        \tparam T source tensor like data to view
        */
        template <concepts::PieTensorLike _TensorLike>
        class const_flatten_view
        {
            using ref_type = flatten_view<const _TensorLike>;

        public:
            using value_type = ref_type::value_type;
            using shape = ref_type::shape;
            constexpr explicit const_flatten_view(const _TensorLike &v) : _ref(v)
            {
            }

            CPIE_VIEW_CONST_CLS_GET_K_DEFINE(_ref)

        private:
            flatten_view<const _TensorLike> _ref;
        };

    } // namespace views

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto v_flatten(_TensorLike &v)
    {
        return views::flatten_view(v);
    };

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto x_flatten(const _TensorLike &v)
    {
        return views::const_flatten_view(v);
    };

    namespace traits
    {
        // using namespace views;

        template <typename _TensorLike>
        struct is_bijective<flatten_view<_TensorLike>> : is_bijective<_TensorLike>
        {
        };

        template <typename _TensorLike>
        struct is_bijective<const_flatten_view<_TensorLike>> : is_bijective<_TensorLike>
        {
        };

        template <typename _TensorLike>
        struct is_contiguous<flatten_view<_TensorLike>> : is_contiguous<_TensorLike>
        {
        };

        template <typename _TensorLike>
        struct is_contiguous<const_flatten_view<_TensorLike>> : is_contiguous<_TensorLike>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_K_T1(flatten_view, _TensorLike, flatten)

    } // namespace traits

    namespace operators::pipes
    {
        CPIE_MPL_PIPES_DEF_XV(flatten)
    } // namespace operators::pipes
}