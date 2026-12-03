#include <iostream>

using Moisture = int;
using Liters = int;
using OperationCount = int;

enum class Action
{
    Exit = 0,
    Status = 1,
    OpenValve = 2,
    CloseValve = 3,
    PulseWater = 4
};

enum class ValveState
{
    Closed,
    Open
};

enum class ActionError
{
    None,
    ValveAlreadyOpen,
    MoistureTooHighForOpen,
    MoistureTooHighForPulse
};

namespace limits
{
    constexpr Moisture minMoisture = 0;
    constexpr Moisture maxMoisture = 100;
    constexpr Moisture maxOpenMoisture = 60;
    constexpr Moisture maxPulseMoisture = 85;
    constexpr Moisture pulseMoistureStep = 20;
    constexpr Liters pulseWaterStep = 5;
    constexpr int minAction = 0;
    constexpr int maxAction = 4;
}

bool isValidMoisture(Moisture moisture)
{
    return moisture >= limits::minMoisture && moisture <= limits::maxMoisture;
}

bool isKnownAction(int code)
{
    return code >= limits::minAction && code <= limits::maxAction;
}

ActionError validateAction(Action action, ValveState valve, Moisture moisture)
{
    if (action == Action::OpenValve)
    {
        if (valve == ValveState::Open)
        {
            return ActionError::ValveAlreadyOpen;
        }
        if (moisture >= limits::maxOpenMoisture)
        {
            return ActionError::MoistureTooHighForOpen;
        }
    }
    else if (action == Action::PulseWater)
    {
        if (valve == ValveState::Open)
        {
            return ActionError::ValveAlreadyOpen;
        }
        if (moisture >= limits::maxPulseMoisture)
        {
            return ActionError::MoistureTooHighForPulse;
        }
    }
    return ActionError::None;
}

ValveState nextValveState(Action action, ValveState current)
{
    if (action == Action::OpenValve)
    {
        return ValveState::Open;
    }
    if (action == Action::CloseValve)
    {
        return ValveState::Closed;
    }
    return current;
}

Moisture nextMoisture(Action action, Moisture current)
{
    if (action == Action::PulseWater)
    {
        Moisture updated = current + limits::pulseMoistureStep;
        if (updated > limits::maxMoisture)
        {
            updated = limits::maxMoisture;
        }
        return updated;
    }
    return current;
}

Liters nextWaterUsed(Action action, Liters current)
{
    if (action == Action::PulseWater)
    {
        return current + limits::pulseWaterStep;
    }
    return current;
}

bool check(bool condition, int caseId)
{
    if (!condition)
    {
        std::cout << "Failed case: " << caseId << "\n";
        return false;
    }
    return true;
}

int main()
{
    bool ok = true;

    ok = ok && check(isValidMoisture(0) && isValidMoisture(100), 1);
    ok = ok && check(!isValidMoisture(-1) && !isValidMoisture(101), 2);
    ok = ok && check(isKnownAction(0) && isKnownAction(4) && !isKnownAction(5), 3);

    ok = ok && check(validateAction(Action::OpenValve, ValveState::Closed, 59) == ActionError::None, 4);
    ok = ok && check(validateAction(Action::OpenValve, ValveState::Closed, 60) == ActionError::MoistureTooHighForOpen, 5);
    ok = ok && check(validateAction(Action::OpenValve, ValveState::Open, 70) == ActionError::ValveAlreadyOpen, 6);

    ok = ok && check(validateAction(Action::PulseWater, ValveState::Closed, 84) == ActionError::None, 7);
    ok = ok && check(validateAction(Action::PulseWater, ValveState::Closed, 85) == ActionError::MoistureTooHighForPulse, 8);
    ok = ok && check(validateAction(Action::PulseWater, ValveState::Open, 90) == ActionError::ValveAlreadyOpen, 9);

    ok = ok && check(
        nextValveState(Action::OpenValve, ValveState::Closed) == ValveState::Open &&
        nextValveState(Action::CloseValve, ValveState::Open) == ValveState::Closed,
        10
    );

    ok = ok && check(
        nextMoisture(Action::PulseWater, 40) == 60 &&
        nextMoisture(Action::PulseWater, 84) == 100,
        11
    );

    ok = ok && check(
        nextWaterUsed(Action::PulseWater, 0) == 5 &&
        nextWaterUsed(Action::OpenValve, 10) == 10,
        12
    );

    if (!ok)
    {
        return 1;
    }

    std::cout << "All 12 checks passed\n";
    return 0;
}
