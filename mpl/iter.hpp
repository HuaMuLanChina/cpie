#ifndef PIE_GEOMETRY_MPL_ITER_HPP
#define PIE_GEOMETRY_MPL_ITER_HPP

#include <iterator>
#include <compare>
#include "virtual_primary_template.hpp"
#include "shape.hpp"
#include "slice.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace details
        {
            template <typename _Tshape, typename _Tslice>
            struct _slice_shapeT
            {
                using _s0 = shape_idx::pop_front_t<_Tshape>;
                using _s1 = shape_idx::push_front_t<_s0, _Tslice::size()>;
                using type = std::conditional_t<_Tslice::size() == 1, _s0._s1>;
            };

            template <typename _Ttag, typename _Tvalue_type, typename _Tpointer, typename _Treference, typename _Tslice>
            struct _iterT
            {
            };

            template <typename _Tvalue_type, typename _Tpointer, typename _Treference, typename _Tslice>
            struct _iterT<std::contiguous_iterator_tag, _Tvalue_type, _Tpointer, _Treference, _Tslice>
            {
                class const_iter
                {
                public:
                    using iterator_category = contiguous_iterator_tag;
                    using value_type = _Tvalue_type;
                    using difference_type = ptrdiff_t;
                    using pointer = const _Tpointer;
                    using reference = const _Treference;
                    constexpr const_iter() noexcept : _Ptr() {}
                    constexpr explicit const_iter(pointer _Parg, size_t _Off = 0) noexcept : _Ptr(_Parg + _Off) {}
                    constexpr explicit const_iter(pointer _Parg) noexcept : _Ptr(_Parg) {}

                    _NODISCARD constexpr reference operator*() const noexcept
                    {
                        return *_Ptr;
                    }

                    _NODISCARD constexpr pointer operator->() const noexcept
                    {
                        return _Ptr;
                    }

                    constexpr const_iter &operator++() noexcept
                    {
                        ++_Ptr;
                        return *this;
                    }

                    constexpr const_iter operator++(int) noexcept
                    {
                        const_iter _Tmp = *this;
                        ++_Ptr;
                        return _Tmp;
                    }

                    constexpr const_iter &operator--() noexcept
                    {
                        --_Ptr;
                        return *this;
                    }

                    constexpr const_iter operator--(int) noexcept
                    {
                        const_iter _Tmp = *this;
                        --_Ptr;
                        return _Tmp;
                    }

                    constexpr const_iter &operator+=(const ptrdiff_t _Off) noexcept
                    {
                        _Ptr += _Off;
                        return *this;
                    }

                    constexpr const_iter &operator-=(const ptrdiff_t _Off) noexcept
                    {
                        _Ptr -= _Off;
                        return *this;
                    }

                    _NODISCARD constexpr ptrdiff_t operator-(const const_iter &_Right) const noexcept
                    {
                        return _Ptr - _Right._Ptr;
                    }

                    _NODISCARD constexpr reference operator[](const ptrdiff_t _Off) const noexcept
                    {
                        return _Ptr[_Off];
                    }

                    _NODISCARD constexpr bool operator==(const const_iter &_Right) const noexcept
                    {
                        return _Ptr == _Right._Ptr;
                    }

                    _NODISCARD constexpr strong_ordering operator<=>(const const_iter &_Right) const noexcept
                    {
                        return _Ptr <=> _Right._Ptr;
                    }

                private:
                    pointer _Ptr;
                }

                class iter : public const_iter
                {
                public:
                    using iterator_category = contiguous_iterator_tag;
                    using value_type = _Tvalue_type;
                    using difference_type = ptrdiff_t;
                    using pointer = _Tpointer;
                    using reference = _Treference;
                    constexpr iter() noexcept : _Ptr() {}
                    constexpr explicit iter(pointer _Parg, size_t _Off = 0) noexcept : _Ptr(_Parg + _Off) {}
                    constexpr explicit iter(pointer _Parg) noexcept : _Ptr(_Parg) {}

                    _NODISCARD constexpr reference operator*() const noexcept
                    {
                        return const_cast<reference>(const_iter::operator*());
                    }

                    _NODISCARD constexpr pointer operator->() const noexcept
                    {
                        return const_cast<pointer>(const_iter::operator->());
                    }

                    constexpr iter &operator++() noexcept
                    {
                        const_iter::operator++();
                        return *this;
                    }

                    constexpr iter operator++(int) noexcept
                    {
                        const_iter _Tmp = *this;
                        const_iter::operator++();
                        return _Tmp;
                    }

                    constexpr iter &operator--() noexcept
                    {
                        const_iter::operator--();
                        return *this;
                    }

                    constexpr iter operator--(int) noexcept
                    {
                        iter _Tmp = *this;
                        const_iter::operator--();
                        return _Tmp;
                    }

                    constexpr iter &operator+=(const ptrdiff_t _Off) noexcept
                    {
                        const_iter::operator+=(_Off);
                        return *this;
                    }

                    constexpr iter operator+(const ptrdiff_t _Off) const noexcept
                    {
                        iter _Tmp = *this;
                        _Tmp += _Off;
                        return _Tmp;
                    }

                    friend constexpr iter operator+(const ptrdiff_t _Off, iter _Next) noexcept
                    {
                        _Next += _Off;
                        return _Next;
                    }

                    constexpr iter &operator-=(const ptrdiff_t _Off) noexcept
                    {
                        const_iter::operator-=(_Off);
                        return *this;
                    }

                    using const_iter::operator-;

                    _NODISCARD constexpr iter operator-(const ptrdiff_t _Off) const noexcept
                    {
                        iter _Tmp = *this;
                        _Tmp -= _Off;
                        return _Tmp;
                    }

                    _NODISCARD constexpr reference operator[](const ptrdiff_t _Off) const noexcept
                    {
                        return const_cast<reference>(const_iter::operator[_Off]);
                    }

                private:
                    pointer _Ptr;
                }
            };

            template <typename _Tvalue_type, typename _Tpointer, typename _Treference, typename _Tslice>
            struct _iterT<std::random_access_iterator_tag, _Tvalue_type, _Tpointer, _Treference, _Tslice>
            {
                class const_iter
                {
                public:
                    using iterator_category = random_access_iterator_tag;
                    using value_type = _Tvalue_type;
                    using difference_type = ptrdiff_t;
                    using pointer = _Tpointer;
                    using reference = _Treference;
                    constexpr const_iter() noexcept : _Ptr() {}
                    constexpr explicit const_iter(pointer _Parg, size_t _Off = 0) noexcept : _Ptr(_Parg), _Indirect_idx(_Off) {}
                    constexpr explicit const_iter(pointer _Parg) noexcept : _Ptr(_Parg), _Indirect_idx(0) {}

                    _NODISCARD constexpr reference operator*() const noexcept
                    {
                        return *(_Ptr + _Tslice[_Indirect_idx]);
                    }

                    _NODISCARD constexpr pointer operator->() const noexcept
                    {
                        return (_Ptr + _Tslice[_Indirect_idx]);
                    }

                    constexpr const_iter &operator++() noexcept
                    {
                        ++_Indirect_idx;
                        return *this;
                    }

                    constexpr const_iter operator++(int) noexcept
                    {
                        const_iter _Tmp = *this;
                        ++_Indirect_idx;
                        return _Tmp;
                    }

                    constexpr const_iter &operator--() noexcept
                    {
                        --_Indirect_idx;
                        return *this;
                    }

                    constexpr const_iter operator--(int) noexcept
                    {
                        const_iter _Tmp = *this;
                        --_Indirect_idx;
                        return _Tmp;
                    }

                    constexpr const_iter &operator+=(const ptrdiff_t _Off) noexcept
                    {
                        _Indirect_idx += _Off;
                        return *this;
                    }

                    constexpr const_iter &operator-=(const ptrdiff_t _Off) noexcept
                    {
                        _Indirect_idx -= _Off;
                        return *this;
                    }

                    _NODISCARD constexpr ptrdiff_t operator-(const const_iter &_Right) const noexcept
                    {
                        return _Indirect_idx - _Right._Indirect_idx;
                    }

                    _NODISCARD constexpr reference operator[](const ptrdiff_t _Off) const noexcept
                    {
                        return _Ptr[_Tslice[_Indirect_idx + _Off]];
                    }

                    _NODISCARD constexpr bool operator==(const const_iter &_Right) const noexcept
                    {
                        return _Ptr == _Right._Ptr && _Indirect_idx == _Right._Indirect_idx;
                    }

                    _NODISCARD constexpr strong_ordering operator<=>(const const_iter &_Right) const noexcept
                    {
                        return (_Ptr + _Tslice[_Indirect_idx]) <=> (_Right._Ptr + _Tslice[_Right._Indirect_idx]);
                    }

                private:
                    pointer _Ptr;
                    size_t _indirect_idx;
                }

                class iter : public const_iter
                {
                public:
                    using iterator_category = random_access_iterator_tag;
                    using value_type = _Tvalue_type;
                    using difference_type = ptrdiff_t;
                    using pointer = _Tpointer;
                    using reference = _Treference;
                    constexpr iter() noexcept : _Ptr() {}
                    constexpr explicit iter(pointer _Parg, size_t _Off = 0) noexcept : _Ptr(_Parg), _Indirect_idx(_Off) {}
                    constexpr explicit iter(pointer _Parg) noexcept : _Ptr(_Parg), _Indirect_idx(0) {}

                    _NODISCARD constexpr reference operator*() const noexcept
                    {
                        return const_cast<reference>(const_iter::operator*());
                    }

                    _NODISCARD constexpr pointer operator->() const noexcept
                    {
                        return const_cast<pointer>(const_iter::operator->());
                    }

                    constexpr iter &operator++() noexcept
                    {
                        const_iter::operator++();
                        return *this;
                    }

                    constexpr iter operator++(int) noexcept
                    {
                        const_iter _Tmp = *this;
                        const_iter::operator++();
                        return _Tmp;
                    }

                    constexpr iter &operator--() noexcept
                    {
                        const_iter::operator--();
                        return *this;
                    }

                    constexpr iter operator--(int) noexcept
                    {
                        iter _Tmp = *this;
                        const_iter::operator--();
                        return _Tmp;
                    }

                    constexpr iter &operator+=(const ptrdiff_t _Off) noexcept
                    {
                        const_iter::operator+=(_Off);
                        return *this;
                    }

                    constexpr iter operator+(const ptrdiff_t _Off) const noexcept
                    {
                        iter _Tmp = *this;
                        _Tmp += _Off;
                        return _Tmp;
                    }

                    friend constexpr iter operator+(const ptrdiff_t _Off, iter _Next) noexcept
                    {
                        _Next += _Off;
                        return _Next;
                    }

                    constexpr iter &operator-=(const ptrdiff_t _Off) noexcept
                    {
                        const_iter::operator-=(_Off);
                        return *this;
                    }

                    using const_iter::operator-;

                    _NODISCARD constexpr iter operator-(const ptrdiff_t _Off) const noexcept
                    {
                        iter _Tmp = *this;
                        _Tmp -= _Off;
                        return _Tmp;
                    }

                    _NODISCARD constexpr reference operator[](const ptrdiff_t _Off) const noexcept
                    {
                        return const_cast<reference>(const_iter::operator[_Off]);
                    }

                private:
                    pointer _Ptr;
                    size_t _indirect_idx;
                }
            };

        } // namespace details

        template <typename _Tshape_object, typename _Tslice>
        struct sliced_shape_iter
        {
            using _shape = dimension_t<_Tshape_object>;
            using _new_shape = details::_slice_shapeT<_shape, _Tslice>;
            using _value_type = reshape_t<_Tshape_object, _new_shape>;
            using _pointer = std::add_pointer_t<_value_type>;
            using _reference = std::add_lvalue_reference_t<_value_type>;
            using _tag = std::conditional_t<slice::is_contiguous, std::contiguous_iterator_tag, std::random_access_iterator_tag>;
            using type = details::_iterT<_tag, _value_type, _pointer, _reference, _Tslice>::type;
        };

        // namespace traits
        // {
        //     template <typename T>
        //     struct iterator
        //     {
        //     };
        // } // namespace traits

        // namespace dispatch
        // {
        //     template <typename tag, typename T>
        //     struct iterator
        //     {
        //         using _pointT = data_type<Tag, T>::type;
        //         using type = iterator<traits::point_tag, _pointT>::type;
        //     };

        //     template <typename T>
        //     struct iterator<traits::point_tag, T>
        //     {
        //     };

        //     template <typename T>
        //     struct iterator<traits::tensor_tag, T>
        //     {
        //     };

        // } // namespace dispatch

        // template <typename T>
        // struct iterator : public dispatch::iterator<tag_t<T>, T>
        // {
        // };
    }
}

#endif