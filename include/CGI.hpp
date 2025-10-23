#pragma once
#include <map>
#include <iostream>
#include "Client.hpp"
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/stat.h>
#include<vector>
#include <sys/time.h>

class cgi
{
public:
    pid_t pid;
    std::string path_script;
    // char** env;
    std::vector<std::string> env;
    std::string executable;
    size_t start_time;
    std::string out_file;
    bool CGI_end;

    cgi();
    cgi(std::string path_script);
    cgi(const cgi& obj);
    cgi& operator=(const cgi& obj);
    ~cgi();
    void CGI_handler(Client& client);
    void build_env(Client& client);
    std::string generate_name_file(Client &client);
    void check_the_proc(Client &client);
    void get_headers_from_cgi(Client &client);
    void insert_headers(Client &client, std::string &buffer);
    void body_from_cgi(Client &client, int end_of_header);
};