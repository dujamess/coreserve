/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/16 03:30:42 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/24 17:14:02 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <sys/socket.h>
#include <sys/types.h>
#include <signal.h>
#include <netdb.h>
#include <iostream>
#include <netinet/in.h>
#include <unistd.h>
#include <vector>
#include "Config.hpp"
#include <cstring>
#include <string>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <stdlib.h>
#include <algorithm>
#include "Client.hpp"
#include <map>
#include <sys/time.h>
#include <signal.h>

class Server {
private:
    std::vector<int> socket_fds;
    std::vector<data_server> configs;
    std::map<int, Client> clients;
public:
    Server();
    Server(std::vector<data_server>  &globalConfig);
    Server(const Server& obj);
    Server& operator=(const Server& obj);
    ~Server();
    void run_servers(std::vector<data_server> &globalConfig);
    bool bindToHost(data_server &globalConfig, int &socketfd);
    void serv_epoll(int *epollfd, struct epoll_event *ev);
    bool check_server(std::vector<data_server> &globalConfig, data_server &current);
    std::string ip_to_string(struct in_addr addr);
    void close_fds();
};
