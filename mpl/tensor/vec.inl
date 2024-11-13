namespace cpie::mpl::shape_idx::details
{
    template <typename T>
    struct is_vectorT : std::false_type
    {
    };

    template <t_dimension Dim>
    // requires shape_requires::gt_than<Dim, 1>::value
    struct is_vectorT<shape_idx::shape<Dim>> : std::true_type
    {
    };
} // namespace cpie::mpl::shape_idx::details