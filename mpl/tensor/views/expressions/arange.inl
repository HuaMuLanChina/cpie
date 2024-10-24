#include "mpl/tensor/views/VIEW_DEFINATION.HXX"
namespace cpie::mpl
{
    namespace views
    {
        template <typename Data_Type, Data_Type _From, Data_Type _To, Data_Type _Step>
        class arange
        {
            constexpr static Data_Type _Div = (_To - _From) / _Step;

        public:
            using value_type = Data_Type;
            using shape = shape_idx::shape<t_dimension((_Div - t_dimension(_Div)) > 0 ? _Div + 1 : _Div)>;

            constexpr explicit arange() {}

            /// @brief Get a coordinate
            /// @tparam K coordinate to get
            /// @return the coordinate
            template <t_dimension K>
            constexpr value_type get() const
            {
                return value_type(K) * _Step + _From;
            }
        };

        template <typename Data_Type, Data_Type _From, Data_Type _To, Data_Type _Step>
        constexpr auto make_exp_arange::make_view()
        {
            return arange<Data_Type, _From, _To, _Step>();
        };
    } // namespace views

    template <typename Data_Type, Data_Type _From, Data_Type _To, Data_Type _Step>
    constexpr auto x_arange()
    {
        return views::make_exp_arange::make_view<Data_Type, _From, _To, _Step>();
    };

    template <typename Data_Type, Data_Type _From, Data_Type _To>
    constexpr auto x_arange()
    {
        return x_arange<Data_Type, _From, _To, Data_Type(1)>();
    };

    template <typename Data_Type, Data_Type _To>
    constexpr auto x_arange()
    {
        return x_arange<Data_Type, Data_Type{}, _To, Data_Type(1)>();
    };

    namespace traits
    {
        using views::arange;
        CPIE_EXP_TRAITS_DEFINE_K(
            CPIE_MACRO_INVOKE_CPIE_MACRO_TEMPLATE_CLS4(arange, CPIE_MACRO_TEMPLATE_ARGS1(Data_Type), CPIE_MACRO_TEMPLATE_ARGS1(_From), CPIE_MACRO_TEMPLATE_ARGS1(_To), CPIE_MACRO_TEMPLATE_ARGS1(_Step)),
            CPIE_MACRO_ARG(CPIE_MACRO_TEMPLATE_ARGS_DEC1(Data_Type), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(Data_Type, _From), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(Data_Type, _To), CPIE_MACRO_TEMPLATE_NONTYPE_ARGS_DEC1(Data_Type, _Step)),
            arange)
    } // namespace traits

} // namespace cpie::mpl
