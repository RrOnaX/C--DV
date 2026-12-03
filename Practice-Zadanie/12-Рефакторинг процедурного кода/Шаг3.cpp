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

Moisture g_moisture = 0;
ValveState g_valve = ValveState::Closed;
OperationCount g_operations = 0;
Liters g_waterUsed = 0;

int main()
{
    std::cout << "Moisture: ";
    if (!(std::cin >> g_moisture))
    {
        std::cout << "Input error\n";
        return static_cast<int>(ExitCode::InputError);
    }
    if (!isValidMoisture(g_moisture))
    {
        std::cout << "Invalid moisture\n";
        return static_cast<int>(ExitCode::InvalidMoisture);
    }

    std::cout << std::boolalpha;
    while (g_operations < limits::maxOperations)
    {
        int code = 0;
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> code))
        {
            std::cout << "Input error\n";
            return static_cast<int>(ExitCode::InputError);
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
        else if (action == Action::Status)
        {
            ++g_operations;
            std::cout << "Status\n";
            std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (action == Action::OpenValve)
        {
            if (validateAction(action, g_valve, g_moisture) != ActionError::None)
            {
                std::cout << "Open denied\n";
            }
            else
            {
                g_valve = nextValveState(action, g_valve);
                ++g_operations;
                std::cout << "Valve opened\n";
                std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
        else if (action == Action::CloseValve)
        {
            g_valve = nextValveState(action, g_valve);
            ++g_operations;
            std::cout << "Valve closed\n";
            std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (action == Action::PulseWater)
        {
            if (validateAction(action, g_valve, g_moisture) != ActionError::None)
            {
                std::cout << "Pulse denied\n";
            }
            else
            {
                g_moisture = nextMoisture(action, g_moisture);
                g_waterUsed = nextWaterUsed(action, g_waterUsed);
                ++g_operations;
                std::cout << "Pulse completed\n";
                std::cout << "Valve open: " << (g_valve == ValveState::Open) << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
    }

    std::cout << "Operations: " << g_operations << "\n";
    std::cout << "Total water: " << g_waterUsed << " L\n";
    return static_cast<int>(ExitCode::Success);
}

