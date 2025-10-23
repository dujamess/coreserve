

#pragma once
#include "HttpMethod.hpp"
#include<iostream>
#include "Client.hpp"
#include <sys/stat.h>
#include <dirent.h>
#include <sys/types.h>
#include "permission.hpp"

class DeleteMethod : public HttpMethod {
    public:
    DeleteMethod();
    DeleteMethod(const DeleteMethod& obj);
    DeleteMethod& operator=(const DeleteMethod& obj);
    ~DeleteMethod();
    HttpMethod* clone() const;
    void method_process(Client &client);
    void path_request(Client &client);
    void Delete_response(Client &client);
    void Build_Delete_response(Client& client);
    void generate_status(Client& client, int statuscode, std::string message);
    void suprime_dossier(std::string& path);
};
