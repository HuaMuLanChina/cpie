# math function/template function
    np.min -> (m\M)in(_m) 
    np.max -> (m\M)ax(_m) 
    np.sum -> (s\S)um(_m) 

# Bypassed c++ math function/template function

x_ expression
i_ inplace operation
i_???_m inplace operation with mask

#### Arithmetic
    std::plus -> (x_\i_)add(_m)
    std::minus -> (x_\i_)subtract(_m)
    std::multiplies -> (x_\i_)multiply(_m)
    std::divides -> (x_\i_)divide(_m)
    std::modulus -> (x_\i_)mod(_m)
    std::negate -> (x_\i_)negative(_m)

#### Basic operations
    std::abs(f\l) -> (x_\i_)fabs(_m)
    std::fmod(f\l) -> (x_\i_)fmod(_m)
    std::remainder(f\l) -> (x_\i_)remainder(_m)
    std::fmax(f\l) -> (x_\i_)fmax(_m)
    std::fmin(f\l) -> (x_\i_)fmin(_m)
    std::fdim(f\l) -> (x_\i_)fdim(_m)

#### Exponential functions
    std::exp(f\l) -> (x_\i_)exp(_m)
    std::exp2(f\l) -> (x_\i_)exp2(_m)
    std::expm1(f\l) -> (x_\i_)expm1(_m)
    std::log(f\l) -> (x_\i_)log(_m)
    std::log10(f\l) -> (x_\i_)log10(_m)
    std::log2(f\l) -> (x_\i_)log2(_m)
    std::log1p(f\l) -> (x_\i_)log1p(_m)

#### Exponential functions
    std::pow(f\l) -> (x_\i_)pow(_m)
    std::sqrt(f\l) -> (x_\i_)sqrt(_m)
    std::cbrt(f\l) -> (x_\i_)cbrt(_m)
    std::hypot(f\l) -> (x_\i_)hypot(_m)

#### Error and gamma functions
    std::erf(f\l) -> (x_\i_)erf(_m)
    std::erfc(f\l) -> (x_\i_)erfc(_m)
    std::tgamma(f\l) -> (x_\i_)tgamma(_m)
    std::lgamma(f\l) -> (x_\i_)lgamma(_m)

#### Nearest integer floating-point operations
    std::ceil(f\l) -> (x_\i_)ceil(_m)
    std::floor(f\l) -> (x_\i_)floor(_m)
    std::trunc(f\l) -> (x_\i_)trunc(_m)
    std::round(f\l) -> (x_\i_)round(_m)
    std::lround(f\l) -> (x_\i_)lround(_m)
    std::llround(f\l) -> (x_\i_)llround(_m)
    std::nearbyint(f\l) -> (x_\i_)nearbyint(_m)
    std::rint(f\l) -> (x_\i_)rint(_m)
    std::lrint(f\l) -> (x_\i_)lrint(_m)
    std::llrint(f\l) -> (x_\i_)llrint(_m)

#### Floating-point manipulation functions
    std::ldexp(f\l) -> (x_\i_)ldexp(_m)
    std::scalbn(f\l) -> (x_\i_)scalbn(_m)
    std::scalbln(f\l) -> (x_\i_)scalbln(_m)
    std::ilogb(f\l) -> (x_\i_)ilogb(_m)
    std::logb(f\l) -> (x_\i_)logb(_m)
    std::nextafter(f\l) -> (x_\i_)nextafter(_m)
    std::nexttoward(f\l) -> (x_\i_)nexttoward(_m)
    std::copysign(f\l) -> (x_\i_)copysign(_m)

#### Classification and comparison
    functional::unary::fpclassify -> (x_\i_)fpclassify(_m)

#### utls
    functional::unary::deg2rad -> (x_\i_)deg2rad(_m)
    functional::unary::rad2deg -> (x_\i_)rad2deg(_m)
    functional::unary::reciprocal -> (x_\i_)reciprocal(_m)
    functional::unary::sign -> (x_\i_)sign(_m)


#### numeric
    functional::binary::lcm -> (x_\i_)lcm(_m)
    functional::binary::gcd -> (x_\i_)gcd(_m)

    cpie::details::heavisideT -> (x_\i_)heaviside(_m)

#### hyperbolic
    std::sinh(f\l) -> (x_\i_)sinh(_m)
    std::cosh(f\l) -> (x_\i_)cosh(_m)
    std::tanh(f\l) -> (x_\i_)tanh(_m)
    std::asinh(f\l) -> (x_\i_)asinh(_m)
    std::acosh(f\l) -> (x_\i_)acosh(_m)
    std::atanh(f\l) -> (x_\i_)atanh(_m)

#### trigonometric
    std::sin(f\l) -> (x_\i_)sin(_m)
    std::cos(f\l) -> (x_\i_)cos(_m)
    std::tan(f\l) -> (x_\i_)tan(_m)
    std::asin(f\l) -> (x_\i_)asin(_m)
    std::acos(f\l) -> (x_\i_)acos(_m)
    std::atan(f\l) -> (x_\i_)atan(_m)
    std::sinc(f\l) -> (x_\i_)sinc(_m)
    std::atan2(f\l) -> (x_\i_)atan2(_m)