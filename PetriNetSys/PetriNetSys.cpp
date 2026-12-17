#include "PetriNet.h"
#include <iostream>
#include <string>

constexpr int PHILOSOPHERS = 5;

// Создание сети задачи "мудрецы"
PetriNet createPhilosophersNet()
{
    PetriNet net;

    // Позиции философов
    for (int i = 0; i < PHILOSOPHERS; ++i)
    {
        net.addPlace("Thinking" + std::to_string(i), 1);
        net.addPlace("LeftFork" + std::to_string(i));
        net.addPlace("Eating" + std::to_string(i));
    }

    // Вилки
    for (int i = 0; i < PHILOSOPHERS; ++i)
        net.addPlace("Fork" + std::to_string(i), 1);

    // Переходы
    for (int i = 0; i < PHILOSOPHERS; ++i)
    {
        const int right = (i + 1) % PHILOSOPHERS;

        // Взять левую вилку
        net.addTransition(
            "TakeLeft" + std::to_string(i),
            {
                {"Thinking" + std::to_string(i), 1},
                {"Fork" + std::to_string(i), 1}
            },
            {
                {"LeftFork" + std::to_string(i), 1}
            }
        );

        // Взять правую вилку и начать есть
        net.addTransition(
            "TakeRight" + std::to_string(i),
            {
                {"LeftFork" + std::to_string(i), 1},
                {"Fork" + std::to_string(right), 1}
            },
            {
                {"Eating" + std::to_string(i), 1}
            }
        );

        // Положить обе вилки
        net.addTransition(
            "PutDown" + std::to_string(i),
            {
                {"Eating" + std::to_string(i), 1}
            },
            {
                {"Thinking" + std::to_string(i), 1},
                {"Fork" + std::to_string(i), 1},
                {"Fork" + std::to_string(right), 1}
            }
        );
    }

    return net;
}

// Обычная работа сети
void normalSimulation()
{
    PetriNet net = createPhilosophersNet();

    std::cout << "\n=== NORMAL SIMULATION ===\n";
    net.printMarking();

    for (int step = 1; step <= 20; ++step)
    {
        auto enabled = net.getEnabledTransitions();

        if (enabled.empty())
        {
            std::cout << "\nNo enabled transitions.\n";
            break;
        }

        std::cout
            << "\nStep "
            << step
            << ": "
            << enabled.front()
            << '\n';

        net.fireTransition(enabled.front());
    }

    net.printMarking();
    net.printEnabledTransitions();
}

// Демонстрация deadlock
void deadlockSimulation()
{
    PetriNet net = createPhilosophersNet();

    std::cout << "\n=== DEADLOCK DEMONSTRATION ===\n";

    // Каждый философ берет левую вилку
    for (int i = 0; i < PHILOSOPHERS; ++i)
    {
        const std::string transition =
            "TakeLeft" + std::to_string(i);

        net.fireTransition(transition);

        std::cout
            << "Philosopher "
            << i
            << " took left fork.\n";
    }

    net.printMarking();

    std::cout << "\nTrying to take right forks:\n";

    // Теперь каждый ждет правую вилку
    for (int i = 0; i < PHILOSOPHERS; ++i)
    {
        const std::string transition =
            "TakeRight" + std::to_string(i);

        if (net.isTransitionEnabled(transition))
        {
            net.fireTransition(transition);
            std::cout
                << "Philosopher "
                << i
                << " started eating.\n";
        }
        else
        {
            std::cout
                << "Philosopher "
                << i
                << " is BLOCKED.\n";
        }
    }

    net.printMarking();
    net.printEnabledTransitions();

    if (!net.hasEnabledTransitions())
    {
        std::cout << "\nDEADLOCK DETECTED!\n";
        std::cout
            << "Every philosopher holds the left fork\n"
            << "and waits for the right fork.\n";
    }
}

int main()
{
    std::cout << "Dining Philosophers - Petri Net\n\n";
    std::cout << "1 - Normal simulation\n";
    std::cout << "2 - Deadlock demonstration\n";
    std::cout << "Choose mode: ";

    int choice;
    std::cin >> choice;

    switch (choice)
    {
    case 1:
        normalSimulation();
        break;

    case 2:
        deadlockSimulation();
        break;

    default:
        std::cout << "Invalid choice.\n";
    }

    return 0;
}