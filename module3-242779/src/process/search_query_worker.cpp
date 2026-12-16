#include <iostream>
#include <string>

int main(int argc, char** argv)
{
    if (argc == 3 && std::string(argv[1]) == "--once") {
        std::cout << "SEARCH_WORKER_OK\t" << argv[2] << '\n';
        return 0;
    }
    std::cout << "Search worker executable. Usage: search_query_worker --once <query>\n";
    return 0;
}
