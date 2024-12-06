#include "mpl/tensor.hpp"
#include "mpl/operators.hpp"

using namespace cpie;
using namespace operators;
using namespace operators::pipes;

int main(int argc, char *arg[])
{
    {
        auto x = x_arange<int, 6>();
        repr(x);
    }

    {
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>();
        repr(x);
    }

    {
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT();
        repr(x);
    }

    {
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>();
        repr(x);
    }

    {
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>();
        repr(x);
    }

    {
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>();
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>();
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>();
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>();
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>();
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>();
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = (x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + 1;
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + 1) == 2;
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add);
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add) > 2;
        repr(x);
    }

    {
        using From = shape_idx::axis_aselect<0, 1>;
        using To = shape_idx::axis_aselect<1, -1>;
        int add[3] = {1, 2, 3};
        int sqr[3] = {1, 2, 3};
        auto x = ((x_arange<int, 6>() | x_Reshape<2, -1>() | x_MT() | x_tile<2>() | x_Expand_dims<-1>() | x_Swapaxes<1, -1>() | x_Moveaxis<From, To>() | x_Repeat<-1, 3>() | x_flip<1>() | x_sub<2, 1>()) + add) | x_hypot(sqr);
        repr(x);
    }

}