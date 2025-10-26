#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <stdio.h>


// exits program with status 1. [[noreturn]] tells compiler this function never returns
[[noreturn]] void die(const char* msg) {
  std::cerr << msg << " failed: " << std::strerror(errno) << "\n";
  std::exit(1);
}

// similar to die, but but does not exit
static void msg(const char* m) {
    std::cerr << m << ": " << std::strerror(errno) << "\n";
}


static void do_something(int connfd) {
  // Make a 64-byte buffer and zero it out
  char rbuf[64] = {};
  ssize_t n = read(connfd, rbuf, sizeof(rbuf) - 1);
  if (n < 0) {
    msg("read() error");
    return;
  }
  printf("client says: %s\n", rbuf);

  char wbuf[] = "world";
  write(connfd, wbuf, strlen(wbuf));
}

int main() {  
  
  // Create socket
  // AF_INET for IPv4, SOCK_STREAM for TCP (DGRAM for UDP)
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  
  // Allow reuse of address:port after restart
  int val = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &val, sizeof(val));
  

  struct sockaddr_in addr = {};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(1234);      // port
  addr.sin_addr.s_addr = htonl(0);   // wildcard IP 0.0.0.0
  int rv = bind(fd, (const struct sockaddr *)&addr, sizeof(addr));
  if (rv) { die("bind()"); }

  // Listen
  rv = listen(fd, SOMAXCONN);
  if (rv) { die("listen()"); }

  while (true) {
    // accept
    struct sockaddr_in client_addr = {};
    socklen_t addrlen = sizeof(client_addr);
    int connfd = accept(fd, (struct sockaddr *)&client_addr, &addrlen);
    if (connfd < 0) {
      continue; //error
    }

    do_something(connfd);
    close(connfd);
  }
}

