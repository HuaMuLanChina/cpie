#include "mpl/virtual_primary_template.hpp"

namespace cpie
{
    template <typename Data_Type, mem_order Order, t_dimension... Dim>
    class Tensor<Data_Type, shape_idx::shape<Dim...>, Order>
    {
    public:
        using value_type = Data_Type;
        using shape = shape_idx::shape<Dim...>;

        // constexpr explicit Tensor(const Tensor &v) = delete;// copy enabled

        constexpr explicit Tensor(Data_Type *v) : _value{v}
        {
        }

        /// @brief Get use a flattened linear address K
        /// @tparam K  to get
        /// @return the data at K
        CPIE_TENSOR_K_GET_SET_TEMPLATE_DECLARE
        constexpr Data_Type const &get() const
        {
            return _value[K];
        }

        /// @brief Use indices K to select data
        /// @tparam K indices
        /// @return the data at K
        CPIE_TENSOR_KS_GET_SET_TEMPLATE_DECLARE
        constexpr Data_Type const &get() const
        {
            return _value[shape_idx::map_indices_2_linear_v<shape, K...>];
        }

        /// @brief Set use a flattened linear address K
        /// @tparam K linear address
        CPIE_TENSOR_K_GET_SET_TEMPLATE_DECLARE
        void set(const Data_Type &v)
        {
            _value[K] = v;
        }

        /// @brief Use indices K to set data
        /// @tparam K indices
        CPIE_TENSOR_KS_GET_SET_TEMPLATE_DECLARE
        void set(const Data_Type &v)
        {
            _value[shape_idx::map_indices_2_linear_v<shape, K...>] = v;
        }

    private:
        Data_Type *_value;
    };

    namespace traits
    {
        template <typename Data_Type, typename Shape, mem_order order>
        struct is_tensor_like<Tensor<Data_Type, Shape, order>> : std::true_type
        {
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct is_const<Tensor<Data_Type, Shape, order>> : std::false_type
        {
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct is_bijective<Tensor<Data_Type, Shape, order>> : std::true_type
        {
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct is_contiguous<Tensor<Data_Type, Shape, order>> : std::true_type
        {
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct is_view<Tensor<Data_Type, Shape, order>> : std::true_type
        {
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct dimension<Tensor<Data_Type, Shape, order>>
        {
            using type = Shape;
        };

        template <typename Data_Type, typename Shape, mem_order order, t_dimension... K>
        struct access<Tensor<Data_Type, Shape, order>, K...>
        {
            static constexpr decltype(auto) get(const Tensor<Data_Type, Shape, order> &p)
            {
                return p.template get<K...>();
            }
            static void set(Tensor<Data_Type, Shape, order> &p, const Data_Type &v)
            {
                p.template set<K...>(v);
            }
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct value_type<Tensor<Data_Type, Shape, order>>
        {
            using type = Data_Type;
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct type_name<Tensor<Data_Type, Shape, order>>
        {
            inline constexpr static const std::string name()
            {
                // type_name<Data_Type>::name() 必须返回const 否则会“堆分配的内存”
                return ("Tensor:" + type_name<Shape>::name() + type_name<Data_Type>::name());
            }
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct repr<Tensor<Data_Type, Shape, order>>
        {
            constexpr static std::string str(const Tensor<Data_Type, Shape, order> &v)
            {
                return utls::shape_format(v);
            }
        };

        template <typename Data_Type, typename Shape, mem_order order>
        struct value_ptr<Tensor<Data_Type, Shape, order>>
        {
            using T = Tensor<Data_Type, Shape, order>;
            static auto ptr(const T &v)
            {
                return &(cpie::get<0>(v));
            }
        };
    }
} // namespace cpie
