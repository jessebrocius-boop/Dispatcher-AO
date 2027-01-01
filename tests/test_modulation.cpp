#undef NDEBUG  // keep assert() active even in release builds
#include <iostream>
#include <cassert>
#include <cmath>
#include "ao_modulation.hpp"

int main() {
    std::cout << "[Dispatcher AO] Initializing modulation matrix verification...\n";

    auto matrix = DispatcherAO::generate_master_matrix();

    // Verify every geometric 2^(1/6) frequency step.
    for (size_t i = 0; i < DispatcherAO::kNumLayers; ++i) {
        double expected = 55.0 * std::pow(2.0, i / 6.0);
        assert(std::abs(matrix[i].frequency - expected) < 1e-2);
    }
    std::cout << "[PASS] Geometric 2^(1/6) frequency progression verified.\n";

    // Verify the adjacent impedance-ratio difference bound.
    for (size_t i = 1; i < DispatcherAO::kNumLayers; ++i) {
        double delta_z = std::abs(matrix[i].z_ratio - matrix[i-1].z_ratio);
        assert(delta_z < 0.1);
    }
    std::cout << "[PASS] Adjacent impedance-ratio difference < 0.1 verified.\n";

    // Verify boundedness across sampled amplitudes, positions, layers, and phases.
    for (double A : {0.1, 1.0, 10.0}) {
        for (double x : {-100.0, -0.5, 0.0, 0.5, 100.0}) {
            for (const auto& layer : matrix) {
                for (double phi : {1.0, 0.1, 1e-6, 1e-12, 0.0}) {
                    double v = DispatcherAO::evaluate_modulation(A, 1.0, x, phi, layer.z_ratio);
                    assert(std::isfinite(v) && std::abs(v) <= A);
                }
            }
        }
    }
    std::cout << "[PASS] Bounded output invariant (|out| <= A) verified at sampled inputs.\n";

    std::cout << "All modulation matrix unit tests passed successfully.\n";
    return 0;
}
