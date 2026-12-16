#include "ipc/CatalogueFifoPublisher.h"
#include "ipc/GuiWorkerPipe.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>

int main()
{
    using namespace library::catalogue;

    std::string response;
    if (!GuiWorkerPipe::roundTrip("ADD_BOOK:OS-101", response) ||
        response != "WORKER_RECEIVED:ADD_BOOK:OS-101") {
        std::cerr << "GUI-worker pipe round-trip failed\n";
        return 1;
    }

    const std::string directory =
        "/tmp/catalogue-ipc-test-" + std::to_string(getpid());
    if (mkdir(directory.c_str(), 0700) == -1) {
        std::cerr << "Could not create FIFO test directory\n";
        return 1;
    }
    const std::string fifo = directory + "/cat2circ";
    if (mkfifo(fifo.c_str(), 0600) == -1) {
        rmdir(directory.c_str());
        std::cerr << "Could not create test FIFO\n";
        return 1;
    }

    int readyPipe[2];
    if (pipe(readyPipe) == -1) {
        unlink(fifo.c_str()); rmdir(directory.c_str());
        return 1;
    }
    const pid_t reader = fork();
    if (reader == -1) {
        close(readyPipe[0]); close(readyPipe[1]);
        unlink(fifo.c_str()); rmdir(directory.c_str());
        return 1;
    }
    if (reader == 0) {
        close(readyPipe[0]);
        const int fd = open(fifo.c_str(), O_RDONLY | O_NONBLOCK);
        if (fd == -1) _exit(2);
        const char ready = 'R';
        if (write(readyPipe[1], &ready, 1) != 1) _exit(4);
        close(readyPipe[1]);
        struct pollfd event { fd, POLLIN, 0 };
        const int readyToRead = poll(&event, 1, 2000);
        char buffer[256]{};
        const ssize_t count = readyToRead > 0
            ? read(fd, buffer, sizeof(buffer) - 1) : -1;
        close(fd);
        _exit(count > 0 && std::string(buffer) ==
              "{\"action\":\"book_updated\"}\n" ? 0 : 3);
    }

    close(readyPipe[1]);
    char ready = 0;
    const ssize_t readyCount = read(readyPipe[0], &ready, 1);
    close(readyPipe[0]);
    const bool published = readyCount == 1 && ready == 'R' &&
        CatalogueFifoPublisher::publish(fifo, "{\"action\":\"book_updated\"}");

    int status = 0;
    pid_t waited;
    do {
        waited = waitpid(reader, &status, 0);
    } while (waited == -1 && errno == EINTR);

    unlink(fifo.c_str());
    rmdir(directory.c_str());

    if (!published || waited != reader || !WIFEXITED(status) ||
        WEXITSTATUS(status) != 0) {
        std::cerr << "Catalogue FIFO publisher test failed\n";
        return 1;
    }

    std::cout << "GUI pipe and Catalogue FIFO self-test: PASS\n";
    return 0;
}
