#include "../../include/Data_server.hpp"

location::location()
{
    this->autoindex = false;
    this->upload = false;
    this->cgi = false;
    this->full_path = "";
}
location::~location()
{
}

data_server::data_server() {
    this->port = -1;
    this->max_body_size = 1000000;
}

data_server::~data_server() {
    
}

std::string  data_server::get_host() const{
    return this->host;
}
std::string data_server::get_root()const{
    return this->root;
}
int data_server::get_port()const{
    return this->port;
}       
size_t data_server::get_max_size()const{
    return this->max_body_size;
}
void data_server::set_max_size(size_t size){
    this->max_body_size = size;
}

void data_server::set_host(std::string  host){
    this->host = host;
}
void data_server::set_root(std::string root){
    this->root = root;
}
void data_server::set_port(int port){
    this->port = port;
}