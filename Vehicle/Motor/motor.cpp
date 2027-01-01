#include "motor.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace {

    constexpr double PI = 3.14159265358979323846;
    constexpr double RPM_TO_RAD_PER_SEC = 2.0 * PI / 60.0;

    // Normalized motor speed: 0% to 100% of maximum RPM.
    constexpr std::array<double, 5> RPM_AXIS = {
        0.0, 0.25, 0.50, 0.75, 1.0
    };

    // Normalized torque load: 0% to 100% of available torque.
    constexpr std::array<double, 5> TORQUE_AXIS = {
        0.0, 0.25, 0.50, 0.75, 1.0
    };

    // Illustrative efficiency map (%).
    // Rows = RPM, columns = torque load.
    // These are representative simulation values, not datasheet data.
    constexpr std::array<std::array<double, 5>, 5> EFFICIENCY_MAP = {{
        {{70.0, 75.0, 78.0, 80.0, 80.0}},
        {{72.0, 85.0, 90.0, 92.0, 91.0}},
        {{70.0, 88.0, 93.0, 95.0, 94.0}},
        {{65.0, 85.0, 92.0, 94.0, 92.0}},
        {{60.0, 80.0, 88.0, 90.0, 88.0}}
    }};

    // Validate inputs before calculating base RPM.
    double calculateBaseRPM(double maxPower, double maxTorque)
    {
        if (!std::isfinite(maxPower) || maxPower <= 0.0 ||
            !std::isfinite(maxTorque) || maxTorque <= 0.0) {
            throw std::invalid_argument(
                "Maximum power and torque must be finite and positive."
            );
        }

        const double result =
            maxPower * 1000.0 * 60.0 / (2.0 * PI * maxTorque);

        if (!std::isfinite(result)) {
            throw std::invalid_argument("Invalid calculated base RPM.");
        }

        return result;
    }

    // Find the two axis indices surrounding a normalized value.
    template <std::size_t N>
    std::size_t findInterval(
        const std::array<double, N>& axis,
        double value
    )
    {
        if (value <= axis.front()) {
            return 0;
        }

        if (value >= axis.back()) {
            return N - 2;
        }

        const auto upper = std::upper_bound(
            axis.begin(), axis.end(), value
        );

        return static_cast<std::size_t>(
            std::distance(axis.begin(), upper) - 1
        );
    }

    // Bilinear interpolation in a 2D table.
    double bilinearInterpolation(
        double x,
        double y,
        const std::array<double, 5>& xAxis,
        const std::array<double, 5>& yAxis,
        const std::array<std::array<double, 5>, 5>& values
    )
    {
        // Keep inputs inside the table boundaries.
        x = std::clamp(x, xAxis.front(), xAxis.back());
        y = std::clamp(y, yAxis.front(), yAxis.back());

        const std::size_t xIndex = findInterval(xAxis, x);
        const std::size_t yIndex = findInterval(yAxis, y);

        const double x1 = xAxis[xIndex];
        const double x2 = xAxis[xIndex + 1];

        const double y1 = yAxis[yIndex];
        const double y2 = yAxis[yIndex + 1];

        const double q11 = values[xIndex][yIndex];
        const double q12 = values[xIndex][yIndex + 1];
        const double q21 = values[xIndex + 1][yIndex];
        const double q22 = values[xIndex + 1][yIndex + 1];

        const double tx = (x - x1) / (x2 - x1);
        const double ty = (y - y1) / (y2 - y1);

        // Interpolate along the torque axis first.
        const double lower = q11 + ty * (q12 - q11);
        const double upper = q21 + ty * (q22 - q21);

        // Then interpolate along the RPM axis.
        return lower + tx * (upper - lower);
    }

} // namespace

Motor::Motor(
    double maxTorque,
    double maxPower,
    double maxRPM
)
    : maxTorque(maxTorque),
      maxPower(maxPower),
      maxRPM(maxRPM),
      baseRPM(calculateBaseRPM(maxPower, maxTorque)),
      currentRPM(0.0),
      currentTorque(0.0),
      currentEfficiency(0.0),
      mechanicalPower(0.0),
      electricalPower(0.0),
      operatingMode(OperatingMode::Stopped)
{
    if (!std::isfinite(maxRPM) || maxRPM <= 0.0) {
        throw std::invalid_argument(
            "Maximum RPM must be finite and positive."
        );
    }

    if (baseRPM >= maxRPM) {
        throw std::invalid_argument(
            "Maximum power must be reached before maximum RPM."
        );
    }
}

double Motor::calculateMaximumTorque(double rpm) const
{
    if (rpm <= baseRPM) {
        return maxTorque;
    }

    const double angularVelocity = rpm * RPM_TO_RAD_PER_SEC;

    const double torque =
        (maxPower * 1000.0) / angularVelocity;

    return std::min(torque, maxTorque);
}

double Motor::calculateEfficiency(double rpm, double torque) const
{
    if (rpm <= 0.0 || torque == 0.0) {
        return 0.0;
    }

    const double availableTorque = calculateMaximumTorque(rpm);

    const double normalizedRPM = rpm / maxRPM;
    const double normalizedTorque = std::abs(torque) / availableTorque;

    return bilinearInterpolation(
        normalizedRPM,
        normalizedTorque,
        RPM_AXIS,
        TORQUE_AXIS,
        EFFICIENCY_MAP
    );
}

void Motor::updatePower()
{
    if (currentRPM <= 0.0 ||
        currentTorque == 0.0 ||
        currentEfficiency <= 0.0) {

        mechanicalPower = 0.0;
        electricalPower = 0.0;
        operatingMode = OperatingMode::Stopped;
        return;
    }

    const double angularVelocity =
        currentRPM * RPM_TO_RAD_PER_SEC;

    mechanicalPower =
        currentTorque * angularVelocity / 1000.0;

    const double efficiencyFraction =
        currentEfficiency / 100.0;

    if (mechanicalPower > 0.0) {
        // Motoring: electrical energy enters the motor.
        electricalPower = mechanicalPower / efficiencyFraction;
        operatingMode = OperatingMode::Motoring;
    }
    else {
        // Regeneration: mechanical energy is converted to electricity.
        electricalPower = mechanicalPower * efficiencyFraction;
        operatingMode = OperatingMode::Regenerating;
    }
}

void Motor::update(double requestedRPM, double requestedTorque)
{
    if (!std::isfinite(requestedRPM) || requestedRPM < 0.0 ||
        !std::isfinite(requestedTorque)) {

        throw std::invalid_argument(
            "Invalid motor operating point."
        );
    }

    currentRPM = std::min(requestedRPM, maxRPM);

    const double availableTorque =
        calculateMaximumTorque(currentRPM);

    // Preserve torque direction and limit its magnitude.
    const double limitedTorque =
        std::min(std::abs(requestedTorque), availableTorque);

    currentTorque = std::copysign(
        limitedTorque,
        requestedTorque
    );

    currentEfficiency =
        calculateEfficiency(currentRPM, currentTorque);

    updatePower();
}