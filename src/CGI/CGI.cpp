#include "../../include/CGI.hpp"

cgi::cgi() {
    this->path_script = "";
    this->pid = -1;
    this->start_time = 0;
    this->out_file = "";
    this->CGI_end = false;
    this->executable = "";
}

cgi::cgi(std::string path_script)
{
    this->path_script = path_script;
    this->pid = -1;
    this->start_time = 0;
    this->out_file = "";
    this->CGI_end = false;
    this->executable = "";
}

cgi::cgi(const cgi &obj) {
    this->path_script = obj.path_script;
    this->pid = obj.pid;
    this->start_time = obj.start_time;
    this->CGI_end = obj.CGI_end;
    this->executable = obj.executable;
}


cgi &cgi::operator=(const cgi &obj)
{
    if (this != &obj) {
        this->path_script = obj.path_script;
        this->pid = obj.pid;
        this->start_time = obj.start_time;
        this->CGI_end = obj.CGI_end;
        this->executable = obj.executable;
    }
    return *this;
}



cgi::~cgi() {
}

void cgi::CGI_handler(Client &client)
{
    this->out_file = "/tmp/" + generate_name_file(client);
    pid_t pid = fork();

    if (pid == -1)
        throw HttpResponse(500, "Internal Server Error");
    if (pid == 0) {
        build_env(client);

        FILE* out = freopen(this->out_file.c_str(), "w", stdout);
        if (!out) {
            std::cerr << "freopen failed: " << std::strerror(errno) << std::endl;
            exit(EXIT_FAILURE);
        }
        if (client.get_request().get_method() == "POST") {
            const std::string& uploaded_file = client.get_uploded_filenames().back();
            FILE* in = freopen(uploaded_file.c_str(), "r", stdin);
            if (!in) {
                std::cerr << "Failed to open input file for reading: " << std::strerror(errno) << std::endl;
                exit(EXIT_FAILURE);
            }
        }

        std::vector<char *> envp(env.size() + 1);
        for (size_t i = 0; i < env.size(); i++)
            envp[i] = (char *)env[i].c_str();
        envp[env.size()] = NULL;

        char* args[3];
        args[0] = const_cast<char*>(this->executable.c_str());
        args[1] = const_cast<char*>(this->path_script.c_str());
        args[2] = NULL;

        execve(executable.c_str(), args, envp.data());

        int pid_child = getpid();
        kill(pid_child, SIGINT);

    } else {
        this->pid = pid;
        struct timeval tv;
        if (gettimeofday(&tv, NULL) == -1) {
            std::cerr << "get_time_of day" << std::endl;
            HttpResponse res(500, "Internal Server Error");
            client.set_response(res);
            client.set_reading_done(true);
            return ;
        }
        this->start_time = tv.tv_sec;
        client.set_reading_done(true);
    }
}

void cgi::build_env(Client &client)
{
    std::stringstream ss;
    ss << client.get_server().get_port();
    std::string tmp_string;
    ss >> tmp_string;
    std::map<std::string, std::string> headers = client.get_request().get_headers();
    this->env.clear();
    this->env.push_back("REQUEST_METHOD=" + client.get_request().get_method());
    this->env.push_back("SERVER_NAME=" + client.get_server().get_host());
    this->env.push_back("SERVER_PORT=" + tmp_string);
    this->env.push_back("QUERY_STRING=" + client.get_request().get_queries());
    this->env.push_back("CONTENT_TYPE=" + headers["Content-Type"]);
    this->env.push_back("SCRIPT_FILENAME=" + client.get_location().full_path);
    this->env.push_back("SERVER_PROTOCOL=" + client.get_request().get_http());
    this->env.push_back("REMOTE_ADDR=" + client.get_ip());
    std::string cookies = "";
    std::map<std::string, std::string>::iterator it = headers.find("Cookie");
    if (it != headers.end())
        cookies = it->second;
    this->env.push_back("HTTP_COOKIE=" + cookies);
    this->env.push_back(std::string("REDIRECT_STATUS=100"));


    if (client.get_request().get_method() == "POST") {
        struct stat file_stat;
        std::string file_name = client.get_uploded_filenames().back();

        if (stat(file_name.c_str(), &file_stat) == -1)
            throw HttpResponse(500, "Internal Server Error");
        std::stringstream ss_len;
        ss_len << file_stat.st_size;
        this->env.push_back(("CONTENT_LENGTH=" + ss_len.str()));
    } 
}

std::string cgi::generate_name_file(Client &client)
{
    struct timeval tv;
    if (gettimeofday(&tv, NULL) == -1) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        client.set_reading_done(true);
    }

    std::stringstream ss;
    ss << "file_" << tv.tv_sec + tv.tv_usec << "_" << client.get_socket_fd();
    return ss.str();
}

void cgi::check_the_proc(Client &client)
{
    int status = 0;
    pid_t state = waitpid(this->pid, &status, WNOHANG);

    if (state == 0) {
        this->CGI_end = false;
        return ;
    }
    if (state == this->pid)
    {
        if (WIFEXITED(status)){
            HttpResponse res(200, "OK");
            client.set_response(res);
            get_headers_from_cgi(client);
            client.get_response().path = this->out_file;
        } else if(WIFSIGNALED(status)) {
            HttpResponse res(502, "Bad Gateway");
            client.set_response(res);
        }
        this->CGI_end = true;
        return ;
    }
    if (state <= -1) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        this->CGI_end = true;
        return ;
    }
}

void cgi::get_headers_from_cgi(Client &client)
{
    std::fstream file(client._cgi->out_file.c_str(), std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        this->CGI_end = true;
        return;
    }

    std::string buf;
    const size_t buffer_size = 1024;
    char buffer[buffer_size];

    while (file.read(buffer, buffer_size) || file.gcount() > 0) {
        buf.append(buffer, file.gcount());

        size_t index = buf.find("\r\n\r\n");
        if (index != std::string::npos) {
            std::string headers = buf.substr(0, index + 2);
            file.close();
            insert_headers(client, headers);
            body_from_cgi(client, index + 4);
            return;
        }

        if (buf.size() > 8192) {
            file.close();
            HttpResponse res(431, "Request Header Fields Too Large");
            client.set_response(res);
            this->CGI_end = true;
            return;
        }
    }

    file.close();
    HttpResponse res(502, "Bad Gateway");
    client.set_response(res);
    this->CGI_end = true;
}


void cgi::insert_headers(Client &client, std::string &buffer)
{
    size_t index = 0;
    size_t pos = 0;

    while ((index = buffer.find("\r\n", pos)) != std::string::npos) {
        std::string header_line = buffer.substr(pos, index - pos);
        pos = index + 2;
        size_t colon_pos = header_line.find(":");
        std::string key = header_line.substr(0, colon_pos);
        std::string value = header_line.substr(colon_pos+1, header_line.length());
        client.get_response().headers[key] = value;
    }
}

void cgi::body_from_cgi(Client &client, int end_of_header)
{
    std::ifstream file(client._cgi->out_file.c_str(), std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        this->CGI_end = true;
        return;
    }

    std::string file_name = this->generate_name_file(client);
    std::ofstream end_file(file_name.c_str(), std::ios::out | std::ios::binary);
    if (!end_file.is_open()) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        this->CGI_end = true;
        file.close();
        return;
    }

    file.seekg(end_of_header, std::ios::beg);
    if (!file) {
        HttpResponse res(502, "Bad Gateway");
        client.set_response(res);
        this->CGI_end = true;
        file.close();
        end_file.close();
        return;
    }

    const size_t buffer_size = 1024;
    char buffer[buffer_size];

    while (file.read(buffer, buffer_size) || file.gcount() > 0) {
        end_file.write(buffer, file.gcount());
    }

    file.close();
    end_file.close();
    remove(this->out_file.c_str());
    this->out_file = file_name;
}

