#include <iostream>

#include "Farmer.h"
#include "Worker.h"

int main(const int argc, char* argv[])
{
    if (argc >= 2 && argv[1] == std::string("-run-farmer"))
    {
        Farmer("tcp://localhost:5000").run();
    }
    else
    {
        Worker("tcp://localhost:5000").run();
    }
    return 0;
}
