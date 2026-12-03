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

enum class ExitCode
{
    Success = 0,
    InputError = 1,
    InvalidMoisture = 2
};

namespace limits
{
    constexpr Moisture minMoisture = 0;
    constexpr Moisture maxMoisture = 100;
    constexpr Moisture maxOpenMoisture = 60;
    constexpr Moisture maxPulseMoisture = 85;
    constexpr Moisture pulseMoistureStep = 20;
    constexpr Liters pulseWaterStep = 5;
    constexpr OperationCount maxOperations = 8;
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

void printActionError(ActionError error)
{
    if (error == ActionError::ValveAlreadyOpen || error == ActionError::MoistureTooHighForOpen)
    {
        std::cout << "Open denied\n";
    }
    else if (error == ActionError::MoistureTooHighForPulse)
    {
        std::cout << "Pulse denied\n";
    }
}

void printActionResult(Action action)
{
    if (action == Action::Status)
    {
        std::cout << "Status\n";
    }
    else if (action == Action::OpenValve)
    {
        std::cout << "Valve opened\n";
    }
    else if (action == Action::CloseValve)
    {
        std::cout << "Valve closed\n";
    }
    else if (action == Action::PulseWater)
    {
        std::cout << "Pulse completed\n";
    }
}

void printTelemetry(ValveState valve, Moisture moisture, Liters waterUsed)
{
    std::cout << "Valve open: " << (valve == ValveState::Open) << "\n";
    std::cout << "Moisture: " << moisture << "%\n";
    std::cout << "Water used: " << waterUsed << " L\n";
}

ExitCode runController(Moisture initialMoisture)
{
    Moisture moisture = initialMoisture;
    ValveState valve = ValveState::Closed;
    OperationCount operations = 0;
    Liters waterUsed = 0;

    std::cout << std::boolalpha;
    while (operations < limits::maxOperations)
    {
        int code = 0;
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> code))
        {
            std::cout << "Input error\n";
            return ExitCode::InputError;
        }

        if (!isKnownAction(code))
        {
            std::cout << "Unknown action\n";
            continue;
        }

        Action action = static_cast<Action>(code);

        if (action == Action::Exit)
        {
            break;
        }

        ActionError error = validateAction(action, valve, moisture);
        if (error != ActionError::None)
        {
            printActionError(error);
            continue;
        }

        valve = nextValveState(action, valve);
        moisture = nextMoisture(action, moisture);
        waterUsed = nextWaterUsed(action, waterUsed);
        ++operations;

        printActionResult(action);
        printTelemetry(valve, moisture, waterUsed);
    }

    std::cout << "Operations: " << operations << "\n";
    std::cout << "Total water: " << waterUsed << " L\n";
    return ExitCode::Success;
}

int main()
{
    Moisture initialMoisture = 0;
    std::cout << "Moisture: ";
    if (!(std::cin >> initialMoisture))
    {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (!isValidMoisture(initialMoisture))
    {
        std::cout << "Invalid moisture\n";
        return static_cast<int>(ExitCode::InvalidMoisture);
    }

    return static_cast<int>(runController(initialMoisture));
}

