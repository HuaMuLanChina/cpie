#ifndef PIE_GEOMETRY_MPL_TENSOR_TO_RANGE_HPP
#define PIE_GEOMETRY_MPL_TENSOR_TO_RANGE_HPP

#include "shape.hpp"
#include "slice.hpp"
#include "virtual_primary_template.hpp"

namespace cpie
{
    namespace mpl
    {
        namespace views
        {
            template <typename T, typename slices = void>
            class trange
            {
            };

            template <typename T>
            class trange<T>
            {
            public:
                using shape = dimension_t<T>;
                using value_type = shape_replacement_t<T, shape_idx::pop_front_t<shape>>;
                using pointer = std::add_pointer_t<value_type>;
                using reference = std::add_lvalue_reference_t<value_type>;

            public:
                class iterator : std::iterator<
                                     std::contiguous_iterator_tag,
                                     value_type,
                                     std::ptrdiff_t,
                                     pointer,
                                     reference>
                {
                public:
                    iterator() noexcept : _Ptr() {}
                    explicit iterator(pointer _Parg, size_t _Off = 0) noexcept : _Ptr(_Parg + _Off) {}

                    _NODISCARD reference operator*() const noexcept
                    {
                        return *_Ptr;
                    }

                    _NODISCARD pointer operator->() const noexcept
                    {
                        return _Ptr;
                    }

                    iterator &operator++() noexcept
                    {
                        ++_Ptr;
                        return *this;
                    }

                    iterator operator++(int) noexcept
                    {
                        iterator _Tmp = *this;
                        ++_Ptr;
                        return _Tmp;
                    }

                    iterator &operator--() noexcept
                    {
                        --_Ptr;
                        return *this;
                    }

                    iterator operator--(int) noexcept
                    {
                        iterator _Tmp = *this;
                        --_Ptr;
                        return _Tmp;
                    }

                    iterator &operator+=(const ptrdiff_t _Off) noexcept
                    {
                        _Ptr += _Off;
                        return *this;
                    }

                    iterator &operator-=(const ptrdiff_t _Off) noexcept
                    {
                        _Ptr -= _Off;
                        return *this;
                    }

                    _NODISCARD ptrdiff_t operator-(const iterator &_Right) const noexcept
                    {
                        return _Ptr - _Right._Ptr;
                    }

                    _NODISCARD reference operator[](const ptrdiff_t _Off) const noexcept
                    {
                        return _Ptr[_Off];
                    }

                    _NODISCARD bool operator==(const iterator &_Right) const noexcept
                    {
                        return _Ptr == _Right._Ptr;
                    }

                    _NODISCARD bool operator<(const iterator &_Right) const noexcept
                    {
                        return _Ptr < _Right._Ptr;
                    }

                private:
                    pointer _Ptr; // beginning of array
                };

                iterator begin() { return iterator(_ptr, 0); }
                iterator end() { return iterator(_ptr, shape_idx::front_t<shape>::value); }
                trange(coords_type_t<T> *p) : _ptr{reinterpret_cast<pointer>(p)} {}
            private:
                pointer _ptr;
            };
        } // namespace views
    }
}

#endif