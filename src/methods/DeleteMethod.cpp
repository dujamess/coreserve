#include "../../include/DeleteMethod.hpp"

DeleteMethod::DeleteMethod()
{
}

DeleteMethod::DeleteMethod(const DeleteMethod& obj) : HttpMethod(obj)
{
    (void) obj;
}

DeleteMethod& DeleteMethod::operator=(const DeleteMethod& obj)
{
    (void) obj;
    return *this;
}

DeleteMethod::~DeleteMethod()
{
}

HttpMethod* DeleteMethod::clone() const {
    return new DeleteMethod(*this);
}

void DeleteMethod::generate_status(Client& client, int statuscode, std::string message)
{
    client.get_response().statusCode = statuscode;
    client.get_response().statusMessage = message;
}
void DeleteMethod::suprime_dossier(std::string& path)
{
    if (permission::check_permission(path))
        throw HttpResponse(403, "Forbidden");
    DIR* dir = opendir(path.c_str());
    struct dirent* input;
    while((input = readdir(dir)))
    {
        if(std::string(input->d_name)!= "." && std::string(input->d_name) != "..")
        {
            struct stat path_stat;
            std::string a = path + "/" + input->d_name;
            stat(a.c_str(),&path_stat);
            if(S_ISDIR(path_stat.st_mode) != 0)
                suprime_dossier(a);
            if(S_ISREG(path_stat.st_mode) != 0)
                remove(a.c_str());
        }
    }
    closedir(dir);
    rmdir(path.c_str());
}
void DeleteMethod::Delete_response(Client &client)
{
    struct stat path_stat;
    if(stat(client.get_response().path.c_str(),&path_stat) != 0)
        throw HttpResponse(404, "Not Found");
    if(S_ISDIR(path_stat.st_mode) != 0)
    {
        if (permission::check_permission(client.get_response().path))
            throw HttpResponse(403, "Forbidden");
        else if(client.get_response().path[client.get_response().path.length() - 1] != '/')
            generate_status(client, 409, "Conflit");
        else
        {
            suprime_dossier(client.get_response().path);
            generate_status(client, 204, "No Content");
        }
    }
    if(S_ISREG(path_stat.st_mode) != 0)
    {
        if (permission::check_permission(client.get_response().path))
            throw HttpResponse(403, "Forbidden");
        remove(client.get_response().path.c_str());
        generate_status(client, 204, "No Content");
    }
}
void DeleteMethod::Build_Delete_response(Client& client)
{
    client.set_reading_done(1);
}
void DeleteMethod::path_request(Client &client)
{
    std::string root =client.get_location().path_location;
    std::string request = client.get_request().get_path();
    std::string path_root = client.get_location()._root;
    size_t pos = request.find(root);
    std::string h= request.substr(pos + root.length());
    client.get_response().path = path_root + h;
    client.get_response().http_v = client.get_request().get_http();
}

void DeleteMethod::method_process(Client &client)
{
    path_request(client);
    Delete_response(client);
    Build_Delete_response(client);
}