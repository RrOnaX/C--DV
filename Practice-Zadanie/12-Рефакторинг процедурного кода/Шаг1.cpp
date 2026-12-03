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

Moisture g_moisture = 0;
bool g_valveOpen = false;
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
    if (g_moisture < limits::minMoisture || g_moisture > limits::maxMoisture)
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

        if (code < limits::minAction || code > limits::maxAction)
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
            std::cout << "Valve open: " << g_valveOpen << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (action == Action::OpenValve)
        {
            if (g_valveOpen)
            {
                std::cout << "Open denied\n";
            }
            else if (g_moisture >= limits::maxOpenMoisture)
            {
                std::cout << "Open denied\n";
            }
            else
            {
                g_valveOpen = true;
                ++g_operations;
                std::cout << "Valve opened\n";
                std::cout << "Valve open: " << g_valveOpen << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
        else if (action == Action::CloseValve)
        {
            g_valveOpen = false;
            ++g_operations;
            std::cout << "Valve closed\n";
            std::cout << "Valve open: " << g_valveOpen << "\n";
            std::cout << "Moisture: " << g_moisture << "%\n";
            std::cout << "Water used: " << g_waterUsed << " L\n";
        }
        else if (action == Action::PulseWater)
        {
            if (g_valveOpen)
            {
                std::cout << "Pulse denied\n";
            }
            else if (g_moisture >= limits::maxPulseMoisture)
            {
                std::cout << "Pulse denied\n";
            }
            else
            {
                g_moisture += limits::pulseMoistureStep;
                if (g_moisture > limits::maxMoisture)
                {
                    g_moisture = limits::maxMoisture;
                }
                g_waterUsed += limits::pulseWaterStep;
                ++g_operations;
                std::cout << "Pulse completed\n";
                std::cout << "Valve open: " << g_valveOpen << "\n";
                std::cout << "Moisture: " << g_moisture << "%\n";
                std::cout << "Water used: " << g_waterUsed << " L\n";
            }
        }
    }

    std::cout << "Operations: " << g_operations << "\n";
    std::cout << "Total water: " << g_waterUsed << " L\n";
    return static_cast<int>(ExitCode::Success);
}
