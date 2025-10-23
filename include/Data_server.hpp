#pragma once
#include"Config.hpp"

class error
{
    public:
        std::string path;
        int         number;
};
class location
{
public:
    std::string                                       path_location;
    std::string                                       _root;
    std::vector<std::pair<int , std::string> >        _to_redirct;
    std::vector<std::string>                          allow_methods;
    std::vector<std::string>                          index;
    bool                                              autoindex;
    bool                                              upload;
    bool                                              cgi;
    std::string                                       Upload_Path;
    std::vector<std::string>                          cgi_path;
    std::vector<std::string>                          cgi_ext;
    std::string                                       full_path;
    location();
    ~location();
    // need here to methods constructor destructor
};


class data_server
{
    private:
        std::string                             host;
        std::string                             root;
        int                                     port;
        size_t                                  max_body_size;

    public:
        data_server();
        ~data_server();
        int serverFd;
        std::vector<std::string>                                        index;
        std::vector<std::string>                                        server_names;
        std::vector<location>                                           locations;
        std::vector<std::pair<int , std::string> >                      errors_page;
        std::string get_host() const;
        std::string get_root()const;
        int         get_port()const;
        size_t       get_max_size()const;

        void set_host(std::string  host);
        void set_root(std::string root);
        void set_port(int port);
        void set_max_size(size_t size);
};
