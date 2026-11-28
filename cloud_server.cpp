#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

int main() {
    const char* env_p = std::getenv("PORT");
    int port = env_p ? std::atoi(env_p) : 10000;

    int s = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));
    listen(s, 20);
    std::cout << "[TIMUR.CLOUD] Сервер запущен в облаке на порту " << port << std::endl;

    while (true) {
        int c = accept(s, nullptr, nullptr);
        if (c < 0) continue;
        std::string buf(8192, 0);
        int n = read(c, &buf.front(), 8191);
        if (n > 0) {
            std::string file = "index.html", mime = "text/html; charset=utf-8";
            if (buf.find("GET /nic") != std::string::npos) file = "nic.html";
            else if (buf.find("GET /ApexLang_Setup.zip") != std::string::npos) {
                file = "ApexLang_Setup.zip";
                mime = "application/zip";
            }
            std::ifstream f(file, std::ios::binary);
            std::ostringstream ss; ss << f.rdbuf();
            std::string body = ss.str();
            if (body.empty()) body = "<h1>TIMUR.CLOUD 24/7 Online!</h1>";

            std::string hdr = "HTTP/1.1 200 OK\r\nContent-Type: " + mime +
                              "\r\nContent-Length: " + std::to_string(body.size()) + "\r\n\r\n";
            write(c, hdr.c_str(), hdr.size());
            write(c, body.data(), body.size());
        }
        close(c);
    }
}
