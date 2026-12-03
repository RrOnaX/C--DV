#include <iostream>

using Temperature = int;
using CommandCount = int;

enum class Command : int
{
    Exit = 0,
    ShowStatus = 1,
    Start = 2,
    Stop = 3
};

enum class Status { Stopped, Running };

enum class CommandError
{
    None,
    AlreadyRunning,
    TemperatureOutsideStartRange
};

enum class ExitCode : int
{
    Success = 0,
    InputError = 1,
    InvalidTemperature = 2
};

namespace settings
{
    constexpr Temperature minTemperature{-50};
    constexpr Temperature maxTemperature{100};
    constexpr Temperature minStartTemperature{0};
    constexpr Temperature maxStartTemperature{40};
    constexpr CommandCount commandLimit{10};
}

bool isValidTemperature(Temperature temperature)
{
    return temperature >= settings::minTemperature
        && temperature <= settings::maxTemperature;
}

CommandError validateCommand(Command command, Status status, Temperature temperature)
{
    if (command == Command::Start)
    {
        if (status == Status::Running)
            return CommandError::AlreadyRunning;
        if (temperature < settings::minStartTemperature
            || temperature > settings::maxStartTemperature)
            return CommandError::TemperatureOutsideStartRange;
    }
    return CommandError::None;
}

Status executeCommand(Command command, Status status)
{
    if (command == Command::Start)
        return Status::Running;
    if (command == Command::Stop)
        return Status::Stopped;
    return status;
}

bool isKnownCommand(int code)
{
    return code == static_cast<int>(Command::Exit)
        || code == static_cast<int>(Command::ShowStatus)
        || code == static_cast<int>(Command::Start)
        || code == static_cast<int>(Command::Stop);
}

namespace telemetry
{
    void printValue(int value)
    {
        std::cout << "Count: " << value << "\n";
    }

    void printValue(double value)
    {
        std::cout << "Reading: " << value << "\n";
    }

    void printSummary(int commandCount, double reading)
    {
        printValue(commandCount);
        printValue(reading);
    }
}

void printStatus(Status status)
{
    std::cout << "Running: "
              << (status == Status::Running) << "\n";
}

int main()
{
    return 0;
}

