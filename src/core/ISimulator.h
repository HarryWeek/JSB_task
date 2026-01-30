#pragma once

/**
 * @brief Minimal simulator interface used by failure models and higher-level code.
 *
 * Implementations expose only the operations required by the failure models
 * (for now, allowing volumetric efficiency to be adjusted).
 */
class ISimulator {
public:
    virtual ~ISimulator() = default;

    virtual void setVolumetricEfficiency(double value) = 0;
};