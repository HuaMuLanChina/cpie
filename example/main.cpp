#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"

#include "mpl/op_math.hpp"

using namespace cpie;

int main(int argc, char *arg[])
{
    using namespace operators;
    using namespace operators::pipes;

    {
        // np.arange(6)
        auto x = x_arange<int, 6>();
        repr(x);
        std::cout << "---------------------" << std::endl;
    }

    {
        // np.arange(6).reshape(2,-1)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(6).reshape(2,-1).transpose()
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.tile(np.arange(6).reshape(2,-1).transpose(),2)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1])
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1)
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:]
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + 1
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = (x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + 1;
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        //(np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + 1)==2
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + 1) == 2;
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        //(np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + [1,2,3])
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add);
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // (np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + [1,2,3])>2
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add) > 2;
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.hypot((np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + [1,2,3]),[1,2,3])
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add) | x_hypot(add);
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[1,2,1:3]
        using namespace views::shape_slc;
        using sl = lranges<lidx1<1>, lidx1<-1>, lrange2<1, 3>>;
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Slice<sl>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[1,2,[2,1,3]]
        using namespace views::shape_slc;
        using sl = lranges<lidx1<1>, lidx1<-1>, lrangeN<2, 1, 3>>;
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Slice<sl>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[-1,...]
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Sub<-1>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[-1,...]
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Sub<-1>();
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.sin(np.arange(5)/24) + np.cos(np.arange(5)/25)
        auto f = [](auto i)
        {
            return std::sin(i / 24.f) + std::cos(i / 25.f);
        };
        auto x = x_arange<float, 5.0f>() | x_unary(f);
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.sin(np.arange(5)/24) + np.cos(np.arange(5)/25)
        auto f = [](auto i, auto j)
        {
            return std::sin(i / 24.f) + std::cos(j / 25.f);
        };
        auto x = x_arange<float, 5.0f>() | x_binary(x_arange<float, 5.0f>(), f);
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.concat([np.arange(6).reshape(2,3),np.arange(6).reshape(2,3)],axis=0)
        auto x = x_arange<int, 6>() | x_reshape<2, 3>() | x_concat<0>(x_arange<int, 6>() | x_reshape<2, 3>());
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.concat([np.arange(6).reshape(2,3),np.arange(6).reshape(2,3)],axis=1)
        auto x = x_arange<int, 6>() | x_reshape<2, 3>() | x_concat<1>(x_arange<int, 6>() | x_reshape<2, 3>());
        repr(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        {
            using T0 = shape_idx::shape<3, 2>;
            using T1 = shape_idx::shape<3, 1>;
            std::cout << std::format("for_broadcasting_i:{}:{}", type_name<T0>, type_name<T1>) << std::endl;
            auto f = [&](auto... i)
            {
                return [=](auto... j)
                {
                    ((std::cout << i << ' '), ...);
                    std::cout << ":";
                    ((std::cout << j << ' '), ...);
                    std::cout << std::endl;
                };
            };
            cpie::utls::for_broadcasting_i<T0, T1>(f);
        }
    }

    // op_math.hpp bypass cmath https://en.cppreference.com/w/cpp/numeric/math
    {
        // np.add(np.arange(3),np.arange(2,5))
        auto x = x_add(x_arange<int, 3>(), x_arange<float, 2.0f, 5.0f>());
        repr(x);
    }

    {
        // np.subtract(np.arange(2,5),np.arange(3))
        auto x = x_subtract(x_arange<float, 2.0f, 5.0f>(), x_arange<int, 3>());
        repr(x);
    }

    {
        // np.multiply(np.arange(2,5),np.arange(3))
        auto x = x_multiply(x_arange<float, 2.0f, 5.0f>(), x_arange<int, 3>());
        repr(x);
    }

    {
        // np.divide(np.arange(2,5),np.arange(3))
        auto x = x_divide(x_arange<float, 2.0f, 5.0f>(), x_arange<int, 3>());
        repr(x);
    }

    {
        // np.mod(np.arange(2,5),np.arange(1,4))
        auto x = x_mod(x_arange<int, 2, 5>(), x_arange<int, 1, 4>());
        repr(x);
    }

    {
        // np.negative(np.arange(-5,-2))
        auto x = x_negative(x_arange<int, -5, -2>());
        repr(x);
    }

    {
        // np.negative(np.arange(-5,-2))
        auto x = x_negative(x_arange<int, -5, -2>());
        repr(x);
    }

    {
        // np.fabs([-1.2, 1.2])
        float t[2] = {-1.2, 1.2};
        auto x = x_fabs(t);
        repr(x);
    }

    {
        // a = np.arange(-3, 3).reshape(3, 2)
        // np.fmod(a, [2,2])
        float t[2] = {2, 2};
        auto x = x_arange<float, -3.0f, 3.0f>() | x_reshape<3, 2>() | x_fmod(t);
        repr(x);
    }

    {
        // a = np.arange(-3, 3).reshape(3, 2)
        // np.fmod(a, [2,2])
        float t[2] = {2, 2};
        auto x = x_arange<float, -3.0f, 3.0f>() | x_reshape<3, 2>() | x_fmod(t);
        repr(x);
    }

    {
        // np.remainder([-3, -2, -1, 1, 2, 3], 2)
        float t[] = {-3, -2, -1, 1, 2, 3};
        auto x = x_remainder(t, 2) | x_copysign(2); // x_remainder work as std::remainder unlike python
        repr(x);
    }

    {
        // np.remainder([-3, -2, -1, 1, 2, 3], 2)
        float t[] = {-3, -2, -1, 1, 2, 3};
        auto x = x_remainder(t, 2) | x_copysign(2); // x_remainder work as std::remainder unlike python
        repr(x);
    }

    {
        // np.remainder([-3, -2, -1, 1, 2, 3], 2)
        float t[] = {-3, -2, -1, 1, 2, 3};
        auto x = x_remainder(t, 2) | x_copysign(2); // x_remainder work as std::remainder unlike python
        repr(x);
    }

    {
        // np.fmax([2, 3, 4], [1, 5, 2])
        float t0[] = {2, 3, 4};
        float t1[] = {1, 5, 2};
        auto x = x_fmax(t0, t1);
        repr(x);
    }

    {
        // np.fmin([2, 3, 4], [1, 5, 2])
        float t0[] = {2, 3, 4};
        float t1[] = {1, 5, 2};
        auto x = x_fmin(t0, t1);
        repr(x);
    }

    {
        // https://en.cppreference.com/w/cpp/numeric/math/fdim
        double t0[] = {4, 1, 4, 1, 1e308};
        double t1[] = {1, 4, -1, -4, -1e308};
        auto x = x_fdim(t0, t1);
        repr(x);
    }

    {
        // np.exp([1,-1])
        float t[] = {1, -1};
        auto x = x_exp(t);
        repr(x);
    }

    {
        // np.exp2([2, 3])
        float t[] = {2, 3};
        auto x = x_exp2(t);
        repr(x);
    }

    {
        // np.expm1(1e-10)
        auto x = x_expm1(1e-10);
        repr(x);
    }

    {
        // np.log([np.e, np.e**2])
        double t[2] = {1, 2};
        auto x = x_log(x_exp(t));
        repr(x);
    }

    {
        // np.log2([0, 1, 2, 2**4])
        double t[] = {0, 1, 2, 16};
        auto x = x_log2(t);
        repr(x);
    }

    {
        // np.log1p([1e-99,1 + 1e-99])
        double t[] = {1e-99, 1 + 1e-99};
        auto x = x_log1p(t);
        repr(x);
    }

    {
        // np.power([0, 1, 2, 3, 4, 5],3)
        double t[] = {0, 1, 2, 3, 4, 5};
        auto x = x_pow(t, 3);
        repr(x);
    }

    {
        // np.sqrt([1,4,9])
        double t[] = {1, 4, 9};
        auto x = x_sqrt(t);
        repr(x);
    }

    {
        // np.cbrt([1,8,27])
        double t[] = {1, 8, 27};
        auto x = x_cbrt(t);
        repr(x);
    }

    {
        // np.hypot(3*np.ones((3, 3)), 4*np.ones((3, 3)))
        auto a = x_constants<float, 1.f, 3, 3>() * 3;
        auto b = x_constants<float, 1.f, 3, 3>() * 4;
        auto x = x_hypot(a, b);
        repr(x);
    }
}