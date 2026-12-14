#pragma once

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>


class PetriNet
{
public:
    using Marking = std::unordered_map<std::string, int>;

private:
    struct Transition
    {
        std::string name;
        Marking input;
        Marking output;
    };

    Marking marking;
    std::vector<Transition> transitions;


    // Íàéòè ïåðåõîä ïî èìåíè
    auto findTransition(const std::string& name)
    {
        return std::find_if(
            transitions.begin(),
            transitions.end(),
            [&](const Transition& t)
            {
                return t.name == name;
            }
        );
    }

    auto findTransition(const std::string& name) const
    {
        return std::find_if(
            transitions.begin(),
            transitions.end(),
            [&](const Transition& t)
            {
                return t.name == name;
            }
        );
    }


    // Validate transition positions and arc weights
    void validateArcs(const Marking& arcs) const
    {
        for (const auto& [place, weight] : arcs)
        {
            if (!marking.contains(place))
                throw std::runtime_error(
                    "Place not found in transition: " + place
                );

            if (weight <= 0)
                throw std::runtime_error(
                    "Arc weight must be positive: " + place
                );
        }
    }


public:

    // Äîáàâèòü ïîçèöèþ
    void addPlace(const std::string& name, int tokens = 0)
    {
        if (marking.contains(name))
            throw std::runtime_error(
                "Place already exists: " + name
            );

        if (tokens < 0)
            throw std::runtime_error(
                "Number of tokens cannot be negative"
            );

        marking[name] = tokens;
    }


    // Äîáàâèòü ïåðåõîä
    void addTransition(
        const std::string& name,
        const Marking& input,
        const Marking& output)
    {
        if (findTransition(name) != transitions.end())
            throw std::runtime_error(
                "Transition already exists: " + name
            );

        validateArcs(input);
        validateArcs(output);

        transitions.push_back({ name, input, output });
    }


    // Ìîæåò ëè ïåðåõîä ñðàáîòàòü?
    bool canFire(const std::string& name) const
    {
        const auto it = findTransition(name);

        if (it == transitions.end())
            throw std::runtime_error(
                "Transition not found: " + name
            );

        for (const auto& [place, required] : it->input)
        {
            auto p = marking.find(place);

            if (p == marking.end() || p->second < required)
                return false;
        }

        return true;
    }


    // Ñðàáîòàòü ïåðåõîäîì
    void fire(const std::string& name)
    {
        const auto it = findTransition(name);

        if (it == transitions.end())
            throw std::runtime_error(
                "Transition not found: " + name
            );

        if (!canFire(name))
            throw std::runtime_error(
                "Transition cannot fire: " + name
            );

        for (const auto& [place, tokens] : it->input)
            marking[place] -= tokens;

        for (const auto& [place, tokens] : it->output)
            marking[place] += tokens;
    }


    // Ïîëó÷èòü äîñòóïíûå ïåðåõîäû
    std::vector<std::string> getEnabledTransitions() const
    {
        std::vector<std::string> result;

        for (const auto& transition : transitions)
        {
            if (canFire(transition.name))
                result.push_back(transition.name);
        }

        return result;
    }


    // Åñòü ëè äîñòóïíûå ïåðåõîäû?
    bool hasEnabledTransitions() const
    {
        return !getEnabledTransitions().empty();
    }


    // Êîëè÷åñòâî ôèøåê â ïîçèöèè
    int tokens(const std::string& place) const
    {
        const auto it = marking.find(place);

        if (it == marking.end())
            throw std::runtime_error(
                "Place not found: " + place
            );

        return it->second;
    }


    // Âûâåñòè ìàðêèðîâêó
    void printMarking() const
    {
        std::cout << "\nCurrent marking:\n";

        for (const auto& [place, tokens] : marking)
        {
            std::cout
                << "  "
                << place
                << " = "
                << tokens
                << '\n';
        }
    }


    // Âûâåñòè äîñòóïíûå ïåðåõîäû
    void printEnabledTransitions() const
    {
        const auto enabled = getEnabledTransitions();

        std::cout << "\nEnabled transitions:\n";

        if (enabled.empty())
        {
            std::cout << "  <none>\n";
            return;
        }

        for (const auto& transition : enabled)
            std::cout << "  " << transition << '\n';
    }
};