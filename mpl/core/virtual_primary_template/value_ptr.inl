namespace cpie
{
    template <typename T>
    auto value_ptr(const T &v)
    {
        return traits::value_ptr<T>::ptr(v);
    }
} /*end cpie::traits*/