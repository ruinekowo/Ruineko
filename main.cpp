#include <iostream>
#include <fstream>
#include <conio.h>
#include <vector>
#include <string>
#include <sstream>
#include "termcolor.hpp"

struct MenuOption
{
    std::string name;
    std::string description;
    bool isExit;
    void (*action)();
};

std::string loadAsciiArt(const std::string &path)
{
    std::ifstream file(path);
    if (!file)
    {
        return "[Missing ASCII art file: " + path + "]";
    }
    std::string line, result;
    while (std::getline(file, line))
    {
        result += line + "\n";
    }
    return result;
}

void add()
{
    double a, b;
    std::cout << "Enter first number: ";
    std::cin >> a;
    std::cout << "Enter second number: ";
    std::cin >> b;
    std::cout << termcolor::yellow << "Result: " << (a + b) << termcolor::reset << "\n";
}

void subtract()
{
    double a, b;
    std::cout << "Enter first number: ";
    std::cin >> a;
    std::cout << "Enter second number: ";
    std::cin >> b;
    std::cout << termcolor::yellow << "Result: " << (a - b) << termcolor::reset << "\n";
}

void multiply()
{
    double a, b;
    std::cout << "Enter first number: ";
    std::cin >> a;
    std::cout << "Enter second number: ";
    std::cin >> b;
    std::cout << termcolor::yellow << "Result: " << (a * b) << termcolor::reset << "\n";
}

void divide()
{
    double a, b;
    std::cout << "Enter first number: ";
    std::cin >> a;
    std::cout << "Enter second number: ";
    std::cin >> b;

    if (b == 0)
    {
        std::cout << termcolor::red << "Error: Cannot divide by zero!" << termcolor::reset << "\n";
        return;
    }

    std::cout << termcolor::yellow << "Result: " << (a / b) << termcolor::reset << "\n";
}

void average()
{
    std::cout << "Enter numbers separated by spaces: ";
    std::cin.ignore();
    std::string input;
    std::getline(std::cin, input);

    std::istringstream iss(input);
    double num, sum = 0;
    int count = 0;

    while (iss >> num)
    {
        sum += num;
        count++;
    }

    if (count == 0)
    {
        std::cout << termcolor::red << "No valid numbers entered!" << termcolor::reset << "\n";
        return;
    }

    double avg = sum / count;
    std::cout << termcolor::green << "Average: " << avg << termcolor::reset << "\n";
}

int main()
{
    std::vector<MenuOption> menu = {
        {"Add", "Add two numbers together", false, add},
        {"Subtract", "Subtract one number from another", false, subtract},
        {"Multiply", "Multiply two numbers", false, multiply},
        {"Divide", "Divide two numbers", false, divide},
        {"Average", "Calculate average of multiple numbers", false, average},
        {"Exit", "Exit the program", true, nullptr}};

    std::string title = loadAsciiArt("ascii_art.txt");

    int selected = 0;
    bool running = true;

    while (running)
    {
        system("cls");

        std::cout << termcolor::yellow << title << termcolor::reset << "\n";

        for (int i = 0; i < (int)menu.size(); ++i)
        {
            if (i == selected)
                std::cout << termcolor::yellow;
            else
                std::cout << termcolor::reset;

            std::cout << "[" << (i + 1) << "] " << menu[i].name << " - " << menu[i].description << termcolor::reset << "\n";
        }

        std::cout << "\nUse " << termcolor::yellow << "[UP][DOWN]" << termcolor::reset << " to move, " << termcolor::yellow << "[ENTER]" << termcolor::reset << " to select.";

        int key = _getch();
        if (key == 224)
        {
            key = _getch();
            if (key == 72)
            {
                selected = (selected - 1 + menu.size()) % menu.size();
            }
            else if (key == 80)
            {
                selected = (selected + 1) % menu.size();
            }
        }
        else if (key == 13)
        {
            system("cls");
            std::cout << "You selected: " << menu[selected].name << "\n";

            if (menu[selected].isExit)
            {
                running = false;
            }
            else
            {
                if (menu[selected].action)
                {
                    menu[selected].action();
                }

                std::cout << "\nPress any key to return...";
                _getch();
            }
        }
    }

    std::cout << termcolor::reset;
    return 0;
}
