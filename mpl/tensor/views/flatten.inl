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
            using shape = shape_idx::shape<dimension_t<_TensorLike>::size()>;
            constexpr explicit flatten_view(_TensorLike &v) : _value{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension K>
            constexpr decltype(auto) get() const
            {
                return cpie::mpl::get<K>(_value);
            }

            /// @brief Set use a flattened linear address K
            /// @tparam K  to get
            template <t_dimension K>
            void set(const value_type &v)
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
        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = shape_idx::shape<shape_idx::prod_v<dimension_t<_TensorLike>>>;
            constexpr explicit const_flatten_view(const _TensorLike &v):_value(v) //: _value{v}
            {
            }

            /// @brief Get use a flattened linear address K
            /// @tparam K  to get
            /// @return the data at K
            template <t_dimension K>
            constexpr decltype(auto) get() const
            {
                return _value.template get<K>();
                // return cpie::mpl::get<K>(_value);
            }

        private:
            // const _TensorLike &_value;
            flatten_view<const _TensorLike> _value;
        };

        template <typename _TensorLike>
        constexpr auto make_flatten::make_view(_TensorLike &v)
        {
            return flatten_view<_TensorLike>(v);
        };

        template <typename _TensorLike>
        constexpr auto make_const_flatten::make_view(const _TensorLike &v)
        {
            return const_flatten_view<_TensorLike>(v);
        };
    } // namespace views

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto v_flatten(_TensorLike &v)
    {
        return views::make_flatten::make_view(v);
    };

    template <concepts::PieTensorLike _TensorLike>
    constexpr auto cv_flatten(const _TensorLike &v)
    {
        return views::make_const_flatten::make_view(v);
    };

    namespace traits
    {
        // using namespace views;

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
}