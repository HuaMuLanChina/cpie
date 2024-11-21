namespace cpie::mpl
{
    template <typename T>
    struct value_type
    {
        using _T = std::remove_cvref_t<T>;
        using type = typename traits::value_type<_T>::type;
    };
}