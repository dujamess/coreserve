#include"../../include/Config.hpp"
int index_location = -1;

std::size_t config::countSpaces(const std::string& str) {
    std::size_t count = 0;
    while (count < str.length() && str[count] == ' ')
        ++count;
    return count;
}

std::size_t config::countFinSpaces(const std::string& str) {
    std::size_t count = 0;
    std::size_t len = str.length();
    
    while (count < len && str[len - 1 - count] == ' ')
        ++count;
    return count;
}

void config::syntax_error(){
    std::cout<<"error syntax config file"<<std::endl;
    exit(0);
}
void config::inisial_swerver(std::string line, int &i){

    std::string value = line.substr(line.find(':') + 1);
    this->valid_value(value);
    std::stringstream  a(value);
    int port;
    a>>port;
    if(this->countSpaces(line) != 2)
        this->syntax_error();
    this->flag = 1;
    data_server _new;
    index_location = -1;
    i++;
    this->shema.push_back(_new);
    this->shema[i].set_port(port);
    this->f_location = 0;
}
void config::valid_upload(int i)
{
    for(unsigned int a = 0; a < this->shema[i].locations.size(); a++)
    {
        if(this->shema[i].locations[a].upload == 1 && this->shema[i].locations[a].Upload_Path.empty())
            this->syntax_error();
    }
}
void config::double_location(int i)
{
    std::vector<std::string> dbl;
    for(unsigned int a = 0; a < this->shema[i].locations.size(); a++)
    {
        std::string path = this->shema[i].locations[a].path_location;
        if (std::find(dbl.begin(), dbl.end(), path) != dbl.end())
            syntax_error();
        dbl.push_back(this->shema[i].locations[a].path_location);
    }
}
void config::argument_server_valid(int i)
{
    if(this->shema[i].get_host().empty() || this->shema[i].get_port() == -1)
        syntax_error();
}
bool config::has_common_server_name(int i, int j)
{
    std::vector<std::string>& names1 = shema[i].server_names;
    std::vector<std::string>& names2 = shema[j].server_names;

    for (size_t k = 0; k < names1.size(); ++k)
    {
        for (size_t l = 0; l < names2.size(); ++l)
        {
            if (names1[k] == names2[l])
                return true;
        }
    }
    return false;
}

void config::check_double_server(int i)
{
    for(int j = 0; j <= i;j++)
    {
        int y = j + 1;
        if(y <= i)
        {
            for(; y <= i; y++)
            {
                if(shema[j].get_port() == shema[y].get_port() &&
                    shema[j].get_host() == shema[y].get_host() && has_common_server_name(i,j))
                    syntax_error();
            }
        }
    }
}
void config::_getline(std::ifstream &file) {
    std::string line;
    int i = -1;
    this->depar = false;
    this->flag_error = 0;
    int v_p = 0;
    while (getline(file, line)) {
        this->objet = 0;
        this->element = 0;
        if(line == "server:" && !this->depar)
            this->depar = 1;
        else 
        {
            if(!this->depar || (this->depar && line == "server:"))
                this->syntax_error();
            if (line.substr(this->countSpaces(line),line.find(":") - this->countSpaces(line)) == "- listen" && this->depar)
            {
                v_p = 1;
                this->inisial_swerver(line,i);
            }
            else if(!line.empty() && v_p == 1)
            {
                if(this->countSpaces(line) == 4 && line.size() > 4)
                    this->objet = 1;
                else if(this->countSpaces(line) == 6 && line.size() > 6)
                    this->element = 1;
                else
                    this->syntax_error();
                this->pars_data(line , i);
                
            }
        }
    }
    if(v_p == 1)
    {
        for(unsigned int a = 0; a < this->shema[i].locations.size(); a++){
            size_t x = this->shema[i].locations[a].cgi_path.size();
            size_t y = this->shema[i].locations[a].cgi_ext.size();
            if(x != y)
            this->syntax_error();
        }
        for(unsigned int a = 0; a < this->shema.size(); a++)
        {
            int j = shema[a].get_port();
            if(j <= 0 || j > 65535)
            this->syntax_error();
        }
        unsigned t = i;
        check_double_server(i);
        for(unsigned int z = 0 ; z <= t; z++)
            valid_upload(z);
        for(unsigned int z = 0 ; z <= t; z++)
            double_location(z);
        for(unsigned int z = 0 ; z <= t; z++)
            argument_server_valid(z);
        check_double_server(i);
    }
    else
        this->syntax_error();
}
