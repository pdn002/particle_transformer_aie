#include <adf.h>
#include "include.h"
#include <vector>

using namespace adf;

class SubGraph0 : public graph{
private:
    kernel dense_0;

public:
    port<input> din;
    port<output> dout;

    SubGraph0(){
        dense_0 = kernel::create(::f0);
        source(dense_0) = "layer_0.cc";
        runtime<ratio>(dense_0) = 1.0;
        connect<stream>(din, dense_0.in[0]);
        connect<stream>(dense_0.out[0], dout);
    }
};

class SubGraph1 : public graph{
private:
    kernel dense_1;

public:
    port<input> din;
    port<output> dout;

    SubGraph1(){
        dense_1 = kernel::create(::f1);
        source(dense_1) = "layer_1.cc";
        runtime<ratio>(dense_1) = 1.0;
        connect<stream>(din, dense_1.in[0]);
        connect<stream>(dense_1.out[0], dout);
    }
};

        // dense_0[0] = kernel::create(::f0);
        // source(dense_0[0]) = "layer_0.cc";
        // runtime<ratio>(dense_0[0]) = 1.0;
        // connect<stream>(AIE_IN.out[0], dense_0[0].in[0]);

        // ff1a[0] = kernel::create(::f1);
        // source(ff1a[0]) = "layer_1.cc";
        // runtime<ratio>(ff1a[0]) = 1.0;
        // connect<stream>(dense_0[0].out[0], ff1a[0].in[0]);

        // connect<stream>(ff1a[0].out[0], AIE_OUT.in[0]);
