#ifdef MSVC_ONLY

namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            template <concepts::Arithmetic _T>
            struct dimension<_T>
            {
                using type = shape_idx::shape<1>;
            };

            template <concepts::Arithmetic _T, t_dimension... K>
            struct access<_T, K...>
            {
                static constexpr auto get(const _T &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <concepts::Arithmetic _T>
            struct tag<_T>
            {
                using type = tensor_tag;
            };

            template <concepts::Arithmetic _T>
            struct data_type<_T>
            {
                using type = _T;
            };

            template <concepts::Arithmetic _T>
            struct coords_type<_T>
            {
                using type = _T;
            };

            template <concepts::Arithmetic _T>
            struct repr<_T>
            {
                constexpr static std::string str(const _T &v)
                {
                    return std::to_string(v);
                }
            };
        } // namespace traits

    } // namespace mpl
} // namespace cpie
#else
namespace cpie
{
    namespace mpl
    {
        namespace traits
        {
            //float
            template <>
            struct dimension<float>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<float, K...>
            {
                static constexpr auto get(const float &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<float>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<float>
            {
                using type = float;
            };

            template <>
            struct coords_type<float>
            {
                using type = float;
            };

            template <>
            struct repr<float>
            {
                constexpr static std::string str(const float &v)
                {
                    return std::to_string(v);
                }
            };

            //bool
            template <>
            struct dimension<bool>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<bool, K...>
            {
                static constexpr auto get(const bool &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<bool>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<bool>
            {
                using type = bool;
            };

            template <>
            struct coords_type<bool>
            {
                using type = bool;
            };

            template <>
            struct repr<bool>
            {
                constexpr static std::string str(const bool &v)
                {
                    return std::to_string(v);
                }
            };

            //double
            template <>
            struct dimension<double>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<double, K...>
            {
                static constexpr auto get(const double &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<double>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<double>
            {
                using type = double;
            };

            template <>
            struct coords_type<double>
            {
                using type = double;
            };

            template <>
            struct repr<double>
            {
                constexpr static std::string str(const double &v)
                {
                    return std::to_string(v);
                }
            };

            //char
            template <>
            struct dimension<char>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<char, K...>
            {
                static constexpr auto get(const char &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<char>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<char>
            {
                using type = char;
            };

            template <>
            struct coords_type<char>
            {
                using type = char;
            };

            template <>
            struct repr<char>
            {
                constexpr static std::string str(const char &v)
                {
                    return std::to_string(v);
                }
            };

            //unsigned char
            template <>
            struct dimension<unsigned char>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<unsigned char, K...>
            {
                static constexpr auto get(const unsigned char &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<unsigned char>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<unsigned char>
            {
                using type = unsigned char;
            };

            template <>
            struct coords_type<unsigned char>
            {
                using type = unsigned char;
            };

            template <>
            struct repr<unsigned char>
            {
                constexpr static std::string str(const unsigned char &v)
                {
                    return std::to_string(v);
                }
            };

            //int
            template <>
            struct dimension<int>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<int, K...>
            {
                static constexpr auto get(const int &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<int>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<int>
            {
                using type = int;
            };

            template <>
            struct coords_type<int>
            {
                using type = int;
            };

            template <>
            struct repr<int>
            {
                constexpr static std::string str(const int &v)
                {
                    return std::to_string(v);
                }
            };

            //unsigned int
            template <>
            struct dimension<unsigned int>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<unsigned int, K...>
            {
                static constexpr auto get(const unsigned int &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<unsigned int>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<unsigned int>
            {
                using type = unsigned int;
            };

            template <>
            struct coords_type<unsigned int>
            {
                using type = unsigned int;
            };

            template <>
            struct repr<unsigned int>
            {
                constexpr static std::string str(const unsigned int &v)
                {
                    return std::to_string(v);
                }
            };

            //short
            template <>
            struct dimension<short>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<short, K...>
            {
                static constexpr auto get(const short &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<short>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<short>
            {
                using type = short;
            };

            template <>
            struct coords_type<short>
            {
                using type = short;
            };

            template <>
            struct repr<short>
            {
                constexpr static std::string str(const short &v)
                {
                    return std::to_string(v);
                }
            };

            //unsigned short
            template <>
            struct dimension<unsigned short>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<unsigned short, K...>
            {
                static constexpr auto get(const unsigned short &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<unsigned short>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<unsigned short>
            {
                using type = unsigned short;
            };

            template <>
            struct coords_type<unsigned short>
            {
                using type = unsigned short;
            };

            template <>
            struct repr<unsigned short>
            {
                constexpr static std::string str(const unsigned short &v)
                {
                    return std::to_string(v);
                }
            };

            //long
            template <>
            struct dimension<long>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<long, K...>
            {
                static constexpr auto get(const long &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<long>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<long>
            {
                using type = long;
            };

            template <>
            struct coords_type<long>
            {
                using type = long;
            };

            template <>
            struct repr<long>
            {
                constexpr static std::string str(const long &v)
                {
                    return std::to_string(v);
                }
            };

            //long long
            template <>
            struct dimension<long long>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<long long, K...>
            {
                static constexpr auto get(const long long &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<long long>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<long long>
            {
                using type = long long;
            };

            template <>
            struct coords_type<long long>
            {
                using type = long long;
            };

            template <>
            struct repr<long long>
            {
                constexpr static std::string str(const long long &v)
                {
                    return std::to_string(v);
                }
            };

            //unsigned long
            template <>
            struct dimension<unsigned long>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<unsigned long, K...>
            {
                static constexpr auto get(const unsigned long &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<unsigned long>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<unsigned long>
            {
                using type = unsigned long;
            };

            template <>
            struct coords_type<unsigned long>
            {
                using type = unsigned long;
            };

            template <>
            struct repr<unsigned long>
            {
                constexpr static std::string str(const unsigned long &v)
                {
                    return std::to_string(v);
                }
            };


            //unsigned long long
            template <>
            struct dimension<unsigned long long>
            {
                using type = shape_idx::shape<1>;
            };

            template <t_dimension... K>
            struct access<unsigned long long, K...>
            {
                static constexpr auto get(const unsigned long long &p)
                {
                    return p;
                }
                // scalar value no set only for reading
            };

            template <>
            struct tag<unsigned long long>
            {
                using type = tensor_tag;
            };

            template <>
            struct data_type<unsigned long long>
            {
                using type = unsigned long long;
            };

            template <>
            struct coords_type<unsigned long long>
            {
                using type = unsigned long long;
            };

            template <>
            struct repr<unsigned long long>
            {
                constexpr static std::string str(const unsigned long long &v)
                {
                    return std::to_string(v);
                }
            };
        } // namespace traits

    } // namespace mpl
} // namespace cpie
#endif