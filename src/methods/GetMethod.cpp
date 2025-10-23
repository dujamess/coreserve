#include "../../include/GetMethod.hpp"

GetMethod::GetMethod() : HttpMethod()
{
    body = new std::fstream();
}

GetMethod::GetMethod(const GetMethod& obj) : HttpMethod(obj)
{
    this->name_file = obj.name_file;
    this->body = new std::fstream();
}

// GetMethod& GetMethod::operator=(const GetMethod& obj)
// {
//     if (this != &obj)
//     {
//         this->name_file = obj.name_file;
//         this->body = new std::fstream();
//     }
//     return *this;
// }

GetMethod::~GetMethod()
{
    delete body;
}

HttpMethod* GetMethod::clone() const {
    return new GetMethod(*this);
}

std::string GetMethod::generate_name_file(Client& client)
{
    struct timeval tv;
    if (gettimeofday(&tv, NULL) == -1) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        client.set_reading_done(true);
    }

    std::stringstream ss;
    ss << "file_" << (tv.tv_sec) + tv.tv_usec;
    return ss.str();
}
void GetMethod::prepare_data_for_response(Client& client, int statuscode, std::string statusmessage)
{
    generate_status(client, statuscode, statusmessage);
    client.set_reading_done(1);
}
void GetMethod::find_extension(Client &client)
{
    std::string extension;
    size_t i = client.get_response().path.rfind('.');
    if( i != std::string::npos)
    {
        extension = client.get_response().path.substr(i + 1);
        if(client.get_response().content_Type.find(extension) != client.get_response().content_Type.end())
            client.get_response().C_type = client.get_response().content_Type[extension];
        else
            client.get_response().C_type = "application/octet-stream";
    }
    else
        client.get_response().C_type = "text/plain";
}

void GetMethod::build_html(Client& client,std::string& contenue)
{
    std::stringstream aa(contenue);
    std::string line;
    client.get_response().statusCode = 200;
    client.get_response().statusMessage = "OK";
    name_file = generate_name_file(client) + ".html";
    client.file_save.push_back(name_file);
    client.get_response().C_type = "html";
    if (!body->is_open())
        body->open(name_file.c_str(),std::ios::out);
    body->write("<!DOCTYPE html>\n", 16);
    body->write("<html lang=\"fr\">\n", 17);
    body->write("<head>\n", 7);
    body->write("    <meta charset=\"UTF-8\">\n", 27);
    body->write("    <title>contenu de la page</title>\n", 38);
    body->write("</head>\n", 8);
    body->write("<body>\n", 7);
    body->write("    <h1>contenu de la page</h1>\n", 32);
    while(std::getline(aa,line,'\n'))
    {
       body->write("    <a href=\"", 13);
       body->write(line.c_str(), line.length());
       body->write("\">", 2);
       body->write(line.c_str(), line.length());
       body->write("</a>\n", 5);
       body->write("<br>", 4);
    }
    body->write("</body>\n", 8);
    body->write("</html>\n", 8);
    body->close();
    client.get_response().path = name_file;
}

void GetMethod::generate_htm(std::string contenue, Client &client)
{
    build_html(client, contenue);
    prepare_data_for_response(client, 200, "OK");
}
void GetMethod::list_contenue_dir(Client &client) 
{
    std::string contenue;
    DIR* dir = opendir(client.get_response().path.c_str());
    
    if(dir == NULL){
        std::cout<<"error open dir"<<std::endl;
        throw HttpResponse(403, "Forbidden");
    }
    struct dirent* input;
    while((input = readdir(dir))){
        if(std::string(input->d_name)!= "." && std::string(input->d_name) != ".."){
            contenue += input->d_name;
            contenue += "\n";
        }
    }
    closedir(dir);
    generate_htm(contenue, client);
}
bool GetMethod::serve_directory(std::vector<std::string> index,Client &client)
{
    for(unsigned int i = 0; i < index.size();i++)
    {
        std::string path = client.get_response().path + index[i];
        if (!permission::check_permission(path)){
            client.get_response().path = client.get_response().path + index[i];
            if(client.is_cgi(client.get_response().path))
                client._cgi->CGI_handler(client);
            else {
                find_extension(client);
                prepare_data_for_response(client, 200, "OK");
            }
            return true;
        }
    }
    return false;
}
void GetMethod::generate_status(Client& client, int statuscode, std::string message)
{
    client.get_response().statusCode = statuscode;
    client.get_response().statusMessage = message;
}

void GetMethod::check_file_diroctory(Client &client)
{
    struct stat path_stat;
    if(stat(client.get_response().path.c_str(), &path_stat) != 0){
        throw HttpResponse(404, "Not Found");
    }
    if(S_ISDIR(path_stat.st_mode) != 0)
    {
        if(client.get_response().path[client.get_response().path.length() - 1] != '/')
        {
            std::string a =  client.get_location().path_location + '/';
            client.get_response().headers["Location"] = a;
            prepare_data_for_response(client, 301, "Moved Permanently");
        }
        else
        {
            if(!serve_directory(client.get_location().index,client))
            {
                if(client.get_location().autoindex)
                    list_contenue_dir(client); 
                else
                    throw HttpResponse(403, "Forbidden");
            }
        }
    }
    if(S_ISREG(path_stat.st_mode) != 0)
    {
        if (permission::check_permission(client.get_response().path))
            throw HttpResponse(403, "Forbidden");
        else
            if(client.is_cgi(client.get_response().path))
                client._cgi->CGI_handler(client);
            else {
                find_extension(client);
                prepare_data_for_response(client, 200, "OK");
            }
    }
}

void GetMethod::match_path(Client& client)
{
    client.get_response().http_v = client.get_request().get_http();
    request_path = client.get_request().get_path();
    client.get_response().path = request_path;
}

void GetMethod::join_path_root(Client& client)
{
    std::string root = client.get_location().path_location;
    std::string path_root = client.get_location()._root;
    size_t pos = request_path.find(root);
    std::string h = request_path.substr(pos + root.length());
    client.get_response().path = path_root + h;
}

void GetMethod::method_process(Client &client)
{
    match_path(client);
    Content_Type(client);
    // find_extension(client);
    join_path_root(client);
    check_file_diroctory(client);
}
