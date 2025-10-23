#pragma once
#include "HttpMethod.hpp"
#include<iostream>
#include "Client.hpp"
#include <sys/stat.h>
#include <dirent.h>
#include <sys/types.h>
#include "permission.hpp"
#include "CGI.hpp"
#include<vector>

class GetMethod : public HttpMethod {
    public:
        std::string                         request_path;
        std::fstream                        *body;
        std::string                         name_file;
        
        GetMethod();
        GetMethod(const GetMethod& obj);
        // GetMethod& operator=(const GetMethod& obj);
        ~GetMethod();
        HttpMethod* clone() const;
        void generate_htm(std::string contenue,Client &client);
        void check_file_diroctory(Client &client);
        void method_process(Client &client);
        bool serve_directory(std::vector<std::string> index,Client &client);
        void list_contenue_dir(Client &client);
        void Content_Type(Client& client);
        void find_extension(Client &client);
        void join_path_root(Client& client);
        void build_html(Client& client,std::string& contenue);
        void generate_status(Client& client, int statuscode, std::string message);
        void prepare_data_for_response(Client& client, int statuscode, std::string statusmessage);
        std::string generate_name_file(Client& client);
        void match_path(Client& client);
};
