#include <unistd.h>

#include "app.h"

void cb_func(evutil_socket_t fd, short what, void *arg) {
        const char *data = static_cast<char *>(arg);
        printf("Got an event on socket %d:%s%s%s%s [%s]\n",
            (int) fd,
            (what&EV_TIMEOUT) ? " timeout" : "",
            (what&EV_READ)    ? " read" : "",
            (what&EV_WRITE)   ? " write" : "",
            (what&EV_SIGNAL)  ? " signal" : "",
            data);

        char buf[32];
        read(fd, buf, sizeof(buf));
}

int main() {
        App& app{App::getInstance()};

        // struct event *ev1 = event_new(eb, STDIN_FILENO, EV_READ|EV_PERSIST, cb_func,
        //    (char*)"Reading event");
        // event_add(ev1, nullptr);

        app.run();

        return 0;
}
