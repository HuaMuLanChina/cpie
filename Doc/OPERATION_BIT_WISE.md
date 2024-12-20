# Bypassed c++ bit wise function/template function

x_ expression
i_ inplace operation
i_???_m inplace operation with mask

#### Bit
    std::bit_not<void> -> (x_\i_)bitwise_not(_m)
    std::bit_and<void> -> (x_\i_)bitwise_and(_m)
    std::bit_or<void> -> (x_\i_)bitwise_or(_m)
    std::bit_xor<void> -> (x_\i_)bitwise_xor(_m)
    functional::binary::bitwise_left_shift<void> -> (x_\i_)bitwise_left_shift(_m)
    functional::binary::bitwise_right_shift<void> -> (x_\i_)bitwise_right_shift(_m)
    std::popcount -> (x_\i_)bitwise_count(_m)