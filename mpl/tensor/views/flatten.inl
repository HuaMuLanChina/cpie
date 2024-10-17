#include "view_macros.hpp"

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
        template <typename _TensorLike>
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
        template <typename _TensorLike>
        class const_flatten_view
        {
        public:
            using value_type = value_type_t<_TensorLike>;
            using shape = shape_idx::shape<dimension_t<_TensorLike>::size()>;
            constexpr explicit const_flatten_view(const _TensorLike &v) : _value{v}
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

        private:
            const _TensorLike &_value;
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

    template <typename _TensorLike>
        requires(!is_const_v<_TensorLike>)
    constexpr auto flatten(_TensorLike &v)
    {
        return views::make_flatten::make_view(v);
    };

    template <typename _TensorLike>
    constexpr auto cflatten(const _TensorLike &v)
    {
        return views::make_const_flatten::make_view(v);
    };

    namespace traits
    {
        using namespace views;

        template <typename _TensorLike>
        struct is_contiguous<flatten_view<_TensorLike>> : is_contiguous<_TensorLike>
        {
        };

        template <typename _TensorLike>
        struct is_contiguous<const_flatten_view<_TensorLike>> : is_contiguous<_TensorLike>
        {
        };

        CPIE_VIEW_TRAITS_DEFINE_K_T1(flatten_view, _TensorLike, flatten)

        // template <typename _TensorLike>
        // struct is_const<flatten_view<_TensorLike>> : std::false_type
        // {
        // };

        // template <typename _TensorLike>
        // struct is_const<const_flatten_view<_TensorLike>> : std::true_type
        // {
        // };

        // template <typename _TensorLike>
        // struct is_view<flatten_view<_TensorLike>> : std::true_type
        // {
        // };

        // template <typename _TensorLike>
        // struct is_view<const_flatten_view<_TensorLike>> : std::true_type
        // {
        // };

        // template <typename _TensorLike>
        // struct dimension<flatten_view<_TensorLike>>
        // {
        //     using type = flatten_view<_TensorLike>::shape;
        // };

        // template <typename _TensorLike>
        // struct dimension<const_flatten_view<_TensorLike>>
        // {
        //     using type = const_flatten_view<_TensorLike>::shape;
        // };

        // template <typename _TensorLike>
        // struct value_type<flatten_view<_TensorLike>>
        // {
        //     using type = flatten_view<_TensorLike>::value_type;
        // };

        // template <typename _TensorLike>
        // struct value_type<const_flatten_view<_TensorLike>>
        // {
        //     using type = const_flatten_view<_TensorLike>::value_type;
        // };

        // template <typename _TensorLike>
        // struct type_name<flatten_view<_TensorLike>>
        // {
        //     inline constexpr static const std::string name()
        //     {
        //         const std::string a = type_name<typename flatten_view<_TensorLike>::shape>::name();
        //         const std::string b = a + type_name<typename flatten_view<_TensorLike>::value_type>::name();
        //         const std::string c = "flatten:" + b;
        //         return c;
        //     }
        // };

        // template <typename _TensorLike>
        // struct type_name<const_flatten_view<_TensorLike>>
        // {
        //     inline constexpr static const std::string name()
        //     {
        //         const std::string a = type_name<typename const_flatten_view<_TensorLike>::shape>::name();
        //         const std::string b = a + type_name<typename const_flatten_view<_TensorLike>::value_type>::name();
        //         const std::string c = "cflatten:" + b;
        //         return c;
        //     }
        // };

        // template <typename _TensorLike>
        // struct repr<flatten_view<_TensorLike>>
        // {
        //     constexpr static std::string str(const flatten_view<_TensorLike> &v)
        //     {
        //         return utls::shape_format(v);
        //     }
        // };

        // template <typename _TensorLike>
        // struct repr<const_flatten_view<_TensorLike>>
        // {
        //     constexpr static std::string str(const const_flatten_view<_TensorLike> &v)
        //     {
        //         return utls::shape_format(v);
        //     }
        // };

        // template <typename T, t_dimension K>
        // struct access<flatten_view<T>, K>
        // {
        //     static constexpr decltype(auto) get(const flatten_view<T> &p)
        //     {
        //         return p.template get<K>();
        //     }

        //     static void set(flatten_view<T> &p, const value_type_t<T> &v)
        //     {
        //         p.template set<K>(v);
        //     }
        // };

        // template <typename T, t_dimension K>
        // struct access<const_flatten_view<T>, K>
        // {
        //     static constexpr decltype(auto) get(const const_flatten_view<T> &p)
        //     {
        //         return p.template get<K>();
        //     }
        // };

    } // namespace traits
}