#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"

using namespace cpie;
using namespace operators;
using namespace operators::pipes;

int main(int argc, char *arg[])
{
    {
        // np.arange(6)
        auto x = x_arange<int, 6>();
        trace(x);
        std::cout << "---------------------" << std::endl;
    }

    {
        // np.arange(6).reshape(2,-1)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(6).reshape(2,-1).transpose()
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.tile(np.arange(6).reshape(2,-1).transpose(),2)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1)
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1])
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1)
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:]
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + 1
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = (x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + 1;
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        //(np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + 1)==2
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + 1) == 2;
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        //(np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + [1,2,3])
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add);
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // (np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + [1,2,3])>2
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add) > 2;
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.hypot((np.flip(np.moveaxis(np.expand_dims(np.tile(np.arange(6).reshape(2,-1).transpose(),2),-1).swapaxes(1,-1),[0,1],[1,-1]).repeat(3,axis=-1),1)[2,1,:] + [1,2,3]),[1,2,3])
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add) | x_hypot(add);
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[1,2,1:3]
        using namespace views::shape_slc;
        using sl = lranges<lidx1<1>, lidx1<-1>, lrange2<1, 3>>;
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Slice<sl>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[1,2,[2,1,3]]
        using namespace views::shape_slc;
        using sl = lranges<lidx1<1>, lidx1<-1>, lrangeN<2, 1, 3>>;
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Slice<sl>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[-1,...]
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Sub<-1>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.arange(24).reshape(2,3,4)[-1,...]
        auto x = x_arange<int, 24>() | x_reshape<2, 3, 4>() | x_Sub<-1>();
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.sin(np.arange(5)/24) + np.cos(np.arange(5)/25)
        auto f = [](auto i)
        {
            return std::sin(i / 24.f) + std::cos(i / 25.f);
        };
        auto x = x_arange<float, 5.0f>() | x_unary(f);
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.sin(np.arange(5)/24) + np.cos(np.arange(5)/25)
        auto f = [](auto i, auto j)
        {
            return std::sin(i / 24.f) + std::cos(j / 25.f);
        };
        auto x = x_arange<float, 5.0f>() | x_binary(x_arange<float, 5.0f>(), f);
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.concat([np.arange(6).reshape(2,3),np.arange(6).reshape(2,3)],axis=0)
        auto x = x_arange<int, 6>() | x_reshape<2, 3>() | x_concat<0>(x_arange<int, 6>() | x_reshape<2, 3>());
        trace(x);
        std::cout << "--------------------------" << std::endl;
    }

    {
        // np.concat([np.arange(6).reshape(2,3),np.arange(6).reshape(2,3)],axis=1)
        auto x = x_arange<int, 6>() | x_reshape<2, 3>() | x_concat<1>(x_arange<int, 6>() | x_reshape<2, 3>());
        trace(x);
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
}