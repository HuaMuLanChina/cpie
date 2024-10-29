namespace cpie::mpl::functional::unary
{
    template <typename _Ty>
    struct abs
    {
        _NODISCARD constexpr auto operator()(const _Ty &_Oprand) const
        {
            return std::abs(_Oprand);
        }
    };
}
