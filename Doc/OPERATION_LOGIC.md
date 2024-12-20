# logic function/template function
    np.all -> (a\A)ll(_m)
    np.allclose -> (a\A)llclose(_m)
    np.any -> (a\A)ny(_m)
# Bypassed c++ logic function/template function

x_ expression
i_ inplace operation
i_???_m inplace operation with mask

#### Bit
    std::logical_and<void> -> x_logical_and
    std::logical_or<void> -> x_logical_or
    functional::binary::logical_xor -> x_logical_xor
    std::logical_not -> (i_\x_)logical_not(_m)
    cpie::details::isclostT -> x_isclose

#### bools
    functional::unary::isfinite -> (i_\x_)isfinite(_m)
    functional::unary::isinf -> (i_\x_)isinf(_m)
    functional::unary::isnan -> (i_\x_)isnan(_m)
    functional::unary::isnormal -> (i_\x_)isnormal(_m)
    functional::unary::signbit -> (i_\x_)signbit(_m)
    functional::binary::isunordered -> (i_\x_)isunordered(_m)

#### compare
    functional::binary::equal_to -> x_equal
    functional::binary::not_equal_to -> x_not_equal
    functional::binary::greater -> x_greater
    functional::binary::greater_equal -> x_greater_equal
    functional::binary::less -> x_less
    functional::binary::less_equal -> x_less_equal

    functional::binary::isgreater -> (i_\x_)isgreater(_m)
    functional::binary::isgreaterequal -> (i_\x_)isgreaterequal(_m)
    functional::binary::isless -> (i_\x_)isless(_m)
    functional::binary::islessequal -> (i_\x_)islessequal(_m)
    functional::binary::islessgreater -> (i_\x_)islessgreater(_m)