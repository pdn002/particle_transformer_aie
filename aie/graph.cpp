#include <adf.h>
#include "include.h"
#include <vector>
#include "layer_graph.h"

using namespace adf;

class MainGraph : public adf::graph {
public:
  input_plio  AIE_IN;
  output_plio AIE_OUT;

  // kernel dense_0 [1];
  // kernel ff1a [1];

  SubGraph0 layer0;
  SubGraph1 layer1;


  MainGraph(){

    AIE_IN = input_plio::create("DataIn", plio_128_bits, "data/input.txt", 1280);
    AIE_OUT = output_plio::create("DataOut", plio_128_bits, "data/out_sim.txt", 10240);

    connect<stream>(AIE_IN.out[0], layer0.din);
    connect<stream>(layer0.dout, layer1.din);
    connect<stream>(layer1.dout, AIE_OUT.in[0]);

    // #include "layer_graph.h"

  }
};

MainGraph mygraph;

int main(void) {
  mygraph.init();
  adf::event::handle h_latency =
    adf::event::start_profiling(mygraph.AIE_IN, mygraph.AIE_OUT,
                                adf::event::io_stream_start_difference_cycles);
  mygraph.run(ITERATIONS);
  mygraph.end();
  long long latency_cycles = adf::event::read_profiling(h_latency);
  adf::event::stop_profiling(h_latency);
  const int AIE_clock_Hz = 1200000000;
  printf("\n\n\n--------GRAPH LATENCY    (First in  -> First out) : %lld cycles, %.1f ns\n\n\n",
         latency_cycles, (1e9 * (double)latency_cycles) / AIE_clock_Hz);
  return 0;
}
