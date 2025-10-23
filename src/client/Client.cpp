/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/20 12:44:50 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/25 02:36:55 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/Client.hpp"

Client::Client()
{
    this->socket_fd = -1;
    this->serverfd = -1;
    this->reading_done = false;
    this->request = HttpRequest();
    this->server = NULL;
    this->matched_location = NULL;
    this->response_sent = false;
    this->_cgi = NULL;
    methods.insert(std::pair<std::string, HttpMethod *>("GET", new GetMethod()));
    methods.insert(std::pair<std::string, HttpMethod *>("DELETE", new DeleteMethod()));
    methods.insert(std::pair<std::string, HttpMethod *>("POST", new PostMethod()));
    this->last_event_time = 0;
    this->response = HttpResponse();
    this->ip_address = "";
    this->uploded_filenames = std::vector<std::string>();
    this->file_save = std::vector<std::string>();
}

Client::Client(int socket_fd, int serverfd)
{
    this->socket_fd = socket_fd;
    this->serverfd = serverfd;
    this->reading_done = false;
    this->request = HttpRequest();
    this->server = NULL;
    this->matched_location = NULL;
    this->response_sent = false;
    this->_cgi = NULL;
    methods.insert(std::pair<std::string, HttpMethod *>("GET", new GetMethod()));
    methods.insert(std::pair<std::string, HttpMethod *>("DELETE", new DeleteMethod()));
    methods.insert(std::pair<std::string, HttpMethod *>("POST", new PostMethod()));
    this->last_event_time = 0;
    this->response = HttpResponse();
    this->ip_address = "";
    this->uploded_filenames = std::vector<std::string>();
    this->file_save = std::vector<std::string>();
}

Client::Client(const Client &obj)
{
    this->socket_fd = obj.socket_fd;
    this->serverfd = obj.serverfd;
    this->reading_done = obj.reading_done;
    this->request = obj.request;
    this->response = obj.response;
    this->response_sent = obj.response_sent;
    this->last_event_time = obj.last_event_time;
    this->server = NULL;
    this->ip_address = obj.ip_address;
    this->uploded_filenames = obj.uploded_filenames;
    this->file_save = obj.file_save;
    this->_cgi = NULL;
    if (obj._cgi)
        this->_cgi = new cgi(*obj._cgi);
    this->server = NULL;
    if (obj.server)
        this->server = new data_server(*obj.server);
    this->matched_location = NULL;
    if (obj.matched_location)
        this->matched_location = new location(*obj.matched_location);
    this->methods.clear();
    for (std::map<std::string, HttpMethod *>::const_iterator it = obj.methods.begin(); it != obj.methods.end(); it++)
    {
        if (it->second)
            this->methods[it->first] = it->second->clone();
        else
            this->methods[it->first] = NULL;
    }
}

Client &Client::operator=(const Client &obj)
{
    if (this != &obj)
    {
        this->socket_fd = obj.socket_fd;
        this->serverfd = obj.serverfd;
        this->reading_done = obj.reading_done;
        this->request = obj.request;
        this->response = obj.response;
        this->response_sent = obj.response_sent;
        this->last_event_time = obj.last_event_time;
        this->ip_address = obj.ip_address;
        this->uploded_filenames = obj.uploded_filenames;
        this->file_save = obj.file_save;
        if (this->_cgi)
            delete this->_cgi;
        this->_cgi = NULL;
        if (obj._cgi)
            this->_cgi = new cgi(*obj._cgi);
        if (this->server)
            delete this->server;
        this->server = NULL;
        if (obj.server)
            this->server = new data_server(*obj.server);
        if (this->matched_location)
            delete this->matched_location;
        this->matched_location = NULL;
        if (obj.matched_location)
            this->matched_location = new location(*obj.matched_location);

        for (std::map<std::string, HttpMethod *>::iterator it = this->methods.begin(); it != this->methods.end(); it++)
        {
            delete it->second;
        }

        this->methods.clear();
        for (std::map<std::string, HttpMethod *>::const_iterator it = obj.methods.begin(); it != obj.methods.end(); it++)
        {
            if (it->second)
                this->methods[it->first] = it->second->clone();
            else
                this->methods[it->first] = NULL;
        }
    }
    return *this;
}

Client::~Client()
{
    if (this->_cgi && this->_cgi->pid != -1) {
        kill(_cgi->pid, SIGKILL);
        _cgi->pid = -1;
    }
    delete server;
    delete matched_location;
    delete _cgi;
    for (std::map<std::string, HttpMethod *>::iterator it = methods.begin(); it != methods.end(); it++)
    {
        delete it->second;
    }
}

void Client::client_core(std::vector<data_server> &globalConfig)
{
    try
    {
        receiveData();
        if (request.get_header_status())
        {
            if (!this->matched_location && !this->server)
            {
                request.checkreqHeader();
                server_matching(globalConfig);
                locationmatch();
                location_check();
            }
            if (this->matched_location && this->server)
                methods[request.get_method()]->method_process(*this);
        }
    }
    catch (HttpResponse &res)
    {
        get_error_path(res);
        this->response = res;
        this->reading_done = true;
    }
}

void Client::receiveData()
{
    size_t read_len = 1024;
    ssize_t size_recev;
    char buf[read_len];

    size_recev = recv(socket_fd, buf, read_len, 0);

    // close socket and drop client
    if (size_recev <= 0)
    {
        if (size_recev < 0)
            std::cerr << "error while receiving the data" << std::endl;
        else
            std::cerr << "client disconnected" << std::endl;
        close(socket_fd);
        return;
    }
    if (size_recev > 0)
    {
        request.append_buffer(buf, size_recev);
    }
    if (!request.get_header_status())
    {
        request.parser();
        // request.printvalue();
    }
}

std::string Client::getHost()
{
    std::string hostname = request.getheader("Host");
    int index = hostname.find(":");
    return hostname.substr(0, index);
}


void Client::server_matching(std::vector<data_server> &globalConfig)
{
    int serverIndex = -1;
    int i = 0;
    int xi = -1;

    for (std::vector<data_server>::iterator it = globalConfig.begin(); it != globalConfig.end(); it++)
    {
        if (it->serverFd == this->serverfd)
        {
            if (xi == -1) {
                xi = i;
            }

            if (std::find(it->server_names.begin(), it->server_names.end(), this->getHost()) != it->server_names.end()) {
                serverIndex = i;
                break;
            }
        }
        i++;
    }

    if (serverIndex == -1) {
        serverIndex = 0;
        if (xi != -1) {
            serverIndex = xi;
        }
    }

    this->server = new data_server(globalConfig[serverIndex]);
}

bool compareLocationByPathSize(const location &a, const location &b)
{
    return a.path_location.size() > b.path_location.size();
}

void Client::locationmatch()
{
    std::string path = request.get_path();
    std::vector<location> locations = server->locations;

    // this to sort the location based on the length
    std::sort(locations.begin(), locations.end(), compareLocationByPathSize);

    for (std::vector<location>::iterator it = locations.begin(); it != locations.end(); it++)
    {
        size_t index = path.find(it->path_location);
        if (index == 0)
        {
            matched_location = new location(*it);
            if (matched_location->_root.empty()) {
                data_server server_tmp = this->get_server();
                matched_location->_root = server_tmp.get_root();
                if (matched_location->index.empty()) {
                    matched_location->index = server_tmp.index;
                }
            }
            break;
        }
    }
    if (!matched_location) {
        data_server server_tmp = this->get_server();
        if (!server_tmp.get_root().empty()) {
                matched_location = new location();
                matched_location->_root = server_tmp.get_root();
                matched_location->index = server_tmp.index;
                matched_location->allow_methods.push_back("GET");
        }
    }
}

void Client::location_check()
{
    if (!matched_location)
        throw HttpResponse(404, "Not Found");
    std::string root = matched_location->_root;
    std::string remaining_uri = request.get_path().erase(0, matched_location->path_location.size());

    size_t index = root.find_last_of("/");
    if (index != std::string::npos && index != root.size() - 1 && !remaining_uri.empty() && remaining_uri[0] != '/')
        root.append("/");
    root.append(remaining_uri);
    char *real_path = realpath(root.c_str(), NULL);
    char *real_root = realpath(matched_location->_root.c_str(), NULL);
    if (!real_path || !real_root)
    {
        if (real_path)
            free(real_path);
        if (real_root)
            free(real_root);
        if(!access(root.c_str(), F_OK) && access(root.c_str(), R_OK)){
            throw HttpResponse(403, "Forbidden");
        }
        throw HttpResponse(404, "Not Found ");
    }
    std::string real_path_str(real_path);
    free(real_path);
    if (real_path_str.find(real_root) != 0)
    {
        free(real_root);
        throw HttpResponse(403, "Forbidden");
    }
    free(real_root);
    std::vector<std::string>::iterator it = std::find(matched_location->allow_methods.begin(), matched_location->allow_methods.end(), request.get_method());
    if (it == matched_location->allow_methods.end())
    {
        throw HttpResponse(405, "Method Not Allowed");
    }

    if (!this->matched_location->_to_redirct.empty()) {
        std::string message;
        if (this->matched_location->_to_redirct.back().first == 307)
            message = "Temporary Redirect";
        else if (this->matched_location->_to_redirct.back().first == 308)
            message = "Permanent Redirect";
        HttpResponse res(this->matched_location->_to_redirct.back().first, message);
        std::cerr << this->matched_location->_to_redirct.back().second << std::endl;
        res.headers["Location"] = this->matched_location->_to_redirct.back().second;
        throw res;
    }

    this->matched_location->full_path = root;
}

HttpRequest &Client::get_request()
{
    return request;
}

data_server &Client::get_server()
{
    return *server;
}

location &Client::get_location()
{
    return *matched_location;
}

int Client::get_socket_fd()
{
    return socket_fd;
}

void Client::set_ip(std::string ip)
{
    ip_address = ip;
}

std::string Client::get_ip()
{
    return ip_address;
}

HttpResponse &Client::get_response()
{
    return this->response;
}

void Client::set_response(HttpResponse &res)
{
    this->response = res;
}

bool Client::get_reading_done()
{
    return reading_done;
}

void Client::set_reading_done(bool flag)
{
    reading_done = flag;
}

void Client::set_response_sent(bool flag)
{
    response_sent = flag;
}

bool Client::get_response_sent()
{
    return response_sent;
}

bool Client::is_cgi(std::string &file_name)
{
    std::string extension;

    if (this->get_location().cgi)
    {
        size_t i = file_name.find_last_of('.');
        if (i != std::string::npos)
        {
            extension = file_name.substr(i, file_name.size() - i);
            if (extension.empty())
                return false;
            std::vector<std::string> cgi_exts = get_location().cgi_ext;
            for (size_t i = 0; i < cgi_exts.size(); i++)
            {
                if (extension == cgi_exts[i])
                {
                    this->_cgi = new cgi(file_name);
                    this->_cgi->executable = get_location().cgi_path[i];
                    return true;
                }
            }
        }
    }
    return false;
}

size_t Client::get_last_event_time()
{
    return this->last_event_time;
}

void Client::set_last_event_time()
{
    struct timeval tv;

    if (gettimeofday(&tv, NULL) == -1)
    {
        HttpResponse res(500, "Internal Server Error");
        this->set_response(res);
        this->set_reading_done(true);
    }
    this->last_event_time = tv.tv_sec;
}

bool Client::check_timeout()
{
    // send response when timed out
    struct timeval tv;

    if (gettimeofday(&tv, NULL) == -1)
    {
        HttpResponse res(500, "Internal Server Error");
        this->set_response(res);
        this->set_reading_done(true);
    }
    if (tv.tv_sec - this->last_event_time > 10)
    {
        HttpResponse res(408, "Request Timeout");
        this->set_response(res);
        this->set_reading_done(true);
        return true;
    }
    return false;
}

std::vector<std::string> &Client::get_uploded_filenames()
{
    return uploded_filenames;
}

void Client::get_error_path(HttpResponse &res)
{
    if (this->server) {
        std::vector<std::pair<int, std::string> > error_pages = this->server->errors_page;

        for (std::vector<std::pair<int, std::string> >::iterator it = error_pages.begin(); it != error_pages.end(); it++)
        {
            if (it->first == res.statusCode)
            {
                res.path = it->second;
            }
        }
    }
}
