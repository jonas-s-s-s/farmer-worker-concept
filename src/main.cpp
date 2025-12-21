#include <iostream>

#include "Farmer.h"
#include "Worker.h"

int main(const int argc, char* argv[])
{
    if (argc >= 2 && argv[1] == std::string("-run-farmer"))
    {
        Farmer(5000, {"localhost:5001"}).run();
    }
    else
    {
        Worker().run();
    }
    return 0;
}
