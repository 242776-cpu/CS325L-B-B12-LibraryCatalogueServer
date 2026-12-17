#include "ipc/CatalogueLookupPublisher.h"
#include "ipc/GuiWorkerPipe.h"
#include "ipc/NdjsonFramer.h"
#include "process/SearchProcessWorker.h"

#include <cassert>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>
#include <sys/stat.h>

int main(int argc, char** argv)
{
    using namespace library::search;
    ipc::NdjsonFramer framer;
    assert(framer.append("{\"a\":1"));
    assert(framer.takeLines().empty());
    assert(framer.append("}\n{\"b\":2}\n"));
    const auto lines = framer.takeLines();
    assert(lines.size() == 2 && lines[0] == "{\"a\":1}" && lines[1] == "{\"b\":2}");
    const auto message = ipc::makeCatalogueLookupMessage("req-1", "BK-20");
    assert(message.find("\"destination\":\"catalogue\"") != std::string::npos);
    assert(message.find("\"action\":\"lookup_book\"") != std::string::npos);

    std::string response, error;
    assert(ipc::GuiWorkerPipe::roundTrip("query:linux", response, &error));
    assert(response == "search-worker:query:linux");

    assert(argc == 2);
    std::string output; int exitCode = -1;
    assert(process::SearchProcessWorker::run(argv[1], "operating systems", output, &exitCode, &error));
    assert(exitCode == 0 && output.find("SEARCH_WORKER_OK\toperating systems") != std::string::npos);

    char tempTemplate[] = "/tmp/b12-search-ipc-XXXXXX";
    char* directory = mkdtemp(tempTemplate);
    assert(directory != nullptr);
    // First create the FIFO while intentionally no reader is present.
    assert(!ipc::CatalogueLookupPublisher::publish(directory, "req-create", "BK-create", &error));
    std::string received;
    std::atomic<bool> readOkay{false};
    std::thread reader([&] {
        const std::string fifo = std::string(directory) + "/search2cat";
        const int fd = open(fifo.c_str(), O_RDONLY);
        if (fd < 0) return;
        char ch = 0;
        while (read(fd, &ch, 1) == 1 && ch != '\n') received.push_back(ch);
        close(fd);
        readOkay.store(true);
    });
    bool published = false;
    for (int attempt = 0; attempt < 100 && !published; ++attempt) {
        published = ipc::CatalogueLookupPublisher::publish(directory, "req-2", "BK-20", &error);
        if (!published) std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    reader.join();
    assert(readOkay.load());
    assert(published);
    assert(received.find("\"book_id\":\"BK-20\"") != std::string::npos);
    const std::string fifo = std::string(directory) + "/search2cat";
    unlink(fifo.c_str()); rmdir(directory);

    std::cout << "Module 3 M3 process and IPC tests: PASS\n";
    return 0;
}
