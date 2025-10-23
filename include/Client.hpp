/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 12:44:47 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/24 19:59:17 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <map>
#include <string>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include "Config.hpp"
#include <cstdlib>
#include <bits/stdc++.h>
#include "Data_server.hpp"
#include <limits.h>
#include <stdlib.h>
#include "HttpRequest.hpp"
#include "HttpResponse.hpp" 
#include "HttpMethod.hpp"
#include <unistd.h>
#include "PostMethod.hpp"
#include "GetMethod.hpp"
#include "DeleteMethod.hpp"
#include<vector>
#include "CGI.hpp"
#include <sys/time.h>


class cgi;
class Client {
private:
    int  socket_fd;
    bool    reading_done;
    HttpRequest  request;
    HttpResponse response;
    int serverfd;
    data_server *server; 
    location *matched_location; 
    std::string ip_address;
    bool response_sent;
    std::map<std::string, HttpMethod*> methods;
    time_t last_event_time;
    std::vector<std::string> uploded_filenames;
    public:
    cgi*            _cgi;
    std::vector<std::string>               file_save;
    Client();
    Client(int socket_fd, int serverfd);
    Client(const Client &obj);
    Client& operator=(const Client &obj);
    ~Client();
    void client_core(std::vector<data_server> &globalConfig);
    void receiveData();
    std::string getHost();
    void server_matching(std::vector<data_server>  &globalConfig);
    void locationmatch();
    void location_check();
    HttpRequest &get_request();
    HttpResponse &get_response();
    void set_response(HttpResponse &res);
    data_server& get_server();
    location& get_location();
    int get_socket_fd();
    void set_ip(std::string ip);
    std::string get_ip();
    bool get_reading_done();
    void set_reading_done(bool flag);
    void set_response_sent(bool flag);
    bool get_response_sent();
    bool is_cgi(std::string& file_name);
    size_t get_last_event_time();
    void set_last_event_time();
    bool check_timeout();
    std::vector<std::string>& get_uploded_filenames();
    void get_error_path(HttpResponse &res);
};
