/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/16 03:30:45 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/24 21:17:19 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/Server.hpp"

Server::Server() {
}

bool Server::bindToHost(data_server &globalConfig, int &socketfd) {
    struct addrinfo hints, *res, *tmp_res;
    struct sockaddr_in address;
    int opt = 1;

    if (setsockopt(socketfd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt))) {
        close(socketfd);
        std::cerr<< "setsockopt probleme" << std::endl;
        return false;
    }
    // i made this part to ge the ip of the host and bind to it instead of binding to 0.0.0.0 
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;  // IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_flags = AI_PASSIVE;
    std::stringstream t;
    t << globalConfig.get_port();
    if (getaddrinfo(globalConfig.get_host().c_str(), t.str().c_str(), &hints, &res) != 0) {
        std::cerr << "getaddrinfo failed of the host: " << globalConfig.get_host() << std::endl;
        close(socketfd);
        if (this->configs.size() == 1)
            exit(EXIT_FAILURE);
        return false;
    }
    for (tmp_res = res; tmp_res != NULL; tmp_res = tmp_res->ai_next) {
        struct sockaddr_in *ipv4 = (struct sockaddr_in *)tmp_res->ai_addr;
        if (tmp_res->ai_family == AF_INET) {
            address.sin_family = AF_INET;
            address.sin_port = htons(globalConfig.get_port());
            address.sin_addr = ipv4->sin_addr;
            std::cerr << "Binding to: " << ip_to_string(address.sin_addr) << std::endl;
            if (bind(socketfd, (struct sockaddr *)&address, sizeof(address)) < 0)
            {
                close(socketfd);
                socketfd = -1;
                std::cerr << "bind failed to: " << ip_to_string(address.sin_addr) << std::endl;
                if (this->configs.size() == 1)
                    exit(EXIT_FAILURE);
                continue;
            }
        }
    }
    freeaddrinfo(res);
    return true;
}

bool Server::check_server(std::vector<data_server> &globalConfig, data_server &current) {
    for (std::vector<data_server>::iterator it = globalConfig.begin(); &(*it) != &current; it++) {
        if (it->get_host() == current.get_host() && it->get_port() == current.get_port()) {
            current.serverFd = it->serverFd;
            return true;
        }
    }
    
    return false;
}

std::string Server::ip_to_string(struct in_addr addr) {
    uint32_t ip = ntohl(addr.s_addr);
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "%u.%u.%u.%u",
                  (ip >> 24) & 0xFF,
                  (ip >> 16) & 0xFF,
                  (ip >> 8) & 0xFF,
                  ip & 0xFF);
    return std::string(buffer);
}

void Server::close_fds() {
    for (std::vector<int>::iterator it = socket_fds.begin(); it != socket_fds.end(); it++) {
        close(*it);
    }
}

Server::Server(std::vector<data_server> &globalConfig)
{
    this->configs = globalConfig;
    int socketfd;

    for (std::vector<data_server>::iterator it = globalConfig.begin(); it != globalConfig.end(); it++) {
        if (check_server(globalConfig, *it))
            continue;
        socketfd = socket(AF_INET, SOCK_STREAM, 0);
        if (socketfd == -1) {
            std::cerr << "socket failed" << std::endl;
            continue;
        }
        it->serverFd = socketfd;
        if (!bindToHost(*it, socketfd))
            continue;
        if (listen(socketfd, 4000) > 0)
        {
            close(socketfd);
            std::cerr << "listen failed" << std::endl;
            continue;
        }
        if (socketfd != -1) {
            socket_fds.push_back(socketfd);
            std::cout << "server is lisning on the port: " << it->get_port() << std::endl;
        }
    }
}

Server::Server(const Server &obj)
{
    this->socket_fds = obj.socket_fds;
    this->configs = obj.configs;
    this->clients = obj.clients;
}

Server &Server::operator=(const Server &obj)
{
    if (this != &obj) {
        this->socket_fds = obj.socket_fds;
        this->configs = obj.configs;
        this->clients = obj.clients;
    }
    return *this;
}

Server::~Server() {}

// this function to add the servers_fds (socket fds) to the epoll instance

void Server::serv_epoll(int *epollfd, struct epoll_event *ev) {
    if (socket_fds.empty()) {
        exit(EXIT_FAILURE);
    } 
    *epollfd = epoll_create(1);
    if (*epollfd == -1) {
        close_fds();
        std::cerr << "creates epoll instance faild" << std::endl;
        exit(EXIT_FAILURE);
    }
    for (std::vector<int>::iterator it = socket_fds.begin(); it != socket_fds.end(); it++) {
        ev->events = EPOLLIN;
        ev->data.fd = *it;
        if (epoll_ctl(*epollfd, EPOLL_CTL_ADD, *it, ev) == -1) {
            close_fds();
            std::cerr << "epoll_ctl: " << *it << " faild" << std::endl;
            exit(EXIT_FAILURE);
        }
    }
}

void Server::run_servers(std::vector<data_server> &globalConfig)
{
    struct epoll_event ev, events[100];
    int epollfd, nfds;
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);

    serv_epoll(&epollfd, &ev);
    while (true)
    {
        nfds = epoll_wait(epollfd, events, 100, -1);
        if (nfds == -1) {
            break;
        }
        for (int i = 0; i < nfds; i++) {
            std::vector<int>::iterator it = std::find(socket_fds.begin(), socket_fds.end(), (events[i].data.fd));
            if (it != socket_fds.end()) {
                int conn_sock = accept(events[i].data.fd, (struct sockaddr *) &addr, &addrlen);
                if (conn_sock == -1) {
                    std::cerr << "Error accepting client connection" << std::endl;
                    continue;
                } else {
                    sockaddr_in serverAddr;
                    socklen_t serverLen = sizeof(serverAddr);
                    if (getsockname(conn_sock, (struct sockaddr*)&serverAddr, &serverLen) == -1) {
                        close(conn_sock);
                        std::cerr << "getsockname error" << std::endl;
                        continue;
                    }
                    int connectedPort = ntohs(serverAddr.sin_port);
                    Client new_client(conn_sock, events[i].data.fd);
                    new_client.set_last_event_time();
                    new_client.set_ip(ip_to_string(addr.sin_addr));
                    clients[conn_sock] = new_client;
                    std::cout << "New client connected ip: " << ip_to_string(addr.sin_addr) << " port: " << connectedPort << std::endl;
                    ev.events = EPOLLIN | EPOLLOUT | EPOLLERR | EPOLLHUP | EPOLLRDHUP;
                    ev.data.fd = conn_sock;
                    if (epoll_ctl(epollfd, EPOLL_CTL_ADD, conn_sock, &ev) == -1) {
                        close(conn_sock);
                        std::cerr << "epoll_ctl: " << conn_sock << " faild" << std::endl;
                        continue;
                    }
                }
            }
            else {
                if (clients.find(events[i].data.fd) == clients.end()) {
                    continue;
                }
                clients.at(events[i].data.fd).check_timeout();
                if (events[i].events & (EPOLLERR | EPOLLHUP | EPOLLRDHUP)) {
                    std::cerr << "client disconected on EPOLLERR" << std::endl;
                    close(events[i].data.fd);
                    clients.erase(events[i].data.fd);
                    continue;
                }
                if ((events[i].events & EPOLLIN) && !clients.at(events[i].data.fd).get_reading_done()) {
                    clients.at(events[i].data.fd).set_last_event_time();
                    clients.at(events[i].data.fd).client_core(globalConfig);
                }
                if ((events[i].events & EPOLLOUT) && clients.at(events[i].data.fd).get_reading_done()) {
                    clients.at(events[i].data.fd).set_last_event_time();
                    if(clients.at(events[i].data.fd)._cgi && !clients.at(events[i].data.fd)._cgi->CGI_end)
                        clients.at(events[i].data.fd)._cgi->check_the_proc(clients.at(events[i].data.fd));
                    if (clients.at(events[i].data.fd)._cgi && !clients.at(events[i].data.fd)._cgi->CGI_end) {
                        struct timeval tv;
                        if (gettimeofday(&tv, NULL) == -1) {
                            HttpResponse res(500, "Internal Server Error");
                            clients.at(events[i].data.fd).set_response(res);
                            clients.at(events[i].data.fd).set_reading_done(true);
                        }
                        if (tv.tv_sec - clients.at(events[i].data.fd)._cgi->start_time > 10) {
                            kill(clients.at(events[i].data.fd)._cgi->pid, SIGKILL);
                            clients.at(events[i].data.fd)._cgi->CGI_end = true;
                            HttpResponse res(504, "Gateway Timeout");
                            clients.at(events[i].data.fd).set_response(res);
                            clients.at(events[i].data.fd)._cgi->pid = -1;
                        } else {
                            continue;
                        }
                    }
                    try {
                        clients.at(events[i].data.fd).get_response().response_format_final(clients.at(events[i].data.fd));
                    } catch (bool e) {
                        close(events[i].data.fd);
                        clients.erase(events[i].data.fd);
                        continue;
                    }
                    if (clients.at(events[i].data.fd).get_response_sent()) {
                        close(events[i].data.fd);
                        clients.erase(events[i].data.fd);
                        continue;
                    }
                }
            }
        }
    }
}
