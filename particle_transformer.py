import numpy as np
from model import AIEModel
from layers import DenseLayer, MHALayer, ResAddLayer


def build_and_run(seed: int = 0):
    rng = np.random.default_rng(seed)

    in_particles, num_feature, ff_dim = 150, 3, 64
    num_feature_pad = 8
    num_particles_pad = 160

    dummy_inp = rng.integers(-128, 128, size=(in_particles, num_feature), dtype=np.int8)
    pad_inp = np.zeros((num_particles_pad, num_feature_pad), dtype=np.int8)
    pad_inp[:in_particles, :num_feature] = dummy_inp

    m, k, n = 4, 8, 8
    model = AIEModel(m=m, k=k, n=n, iterations=1)

    W_fc0 = rng.integers(-128, 128, size=(num_feature_pad, ff_dim), dtype=np.int8)
    dense0 = DenseLayer(name='dense_0', weight=W_fc0, shift=2, relu=True)
    model.add_layer(dense0, inputs=[None])  # connect to AIE_IN under the hood

    W_fc1 = rng.integers(-128, 128, size=(ff_dim, ff_dim), dtype=np.int8)
    dense1 = DenseLayer(name='ff1a', weight=W_fc1, shift=3, relu=True)
    model.add_layer(dense1, inputs=[dense0])

    y = model.forward(pad_inp)
    print(f"\nModel completed. Output shape: {y.shape}")
    return y


if __name__ == "__main__":
    build_and_run()
