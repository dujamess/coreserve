#include"../../include/Config.hpp"

config::config() {
    this->flag = 0;
    this->element = 0;
    this->objet = 0;
}

void config::valid_value(std::string value){
    if(this->countFinSpaces(value) != 0 || this->countSpaces(value) != 1)
        this->syntax_error();
}

void config::methode_allowed(std::string line){
    if(line != "DELETE" && line != "POST" && line != "GET")
        this->syntax_error();
}

void config::pars_host(std::string value, int i)
{
    if(value == "localhost")
        value = "127.0.0.1";
    std::stringstream a(value);
    std::string line;
    int part_count = 0;
    while(std::getline(a,line,'.'))
    {
        if(this->countFinSpaces(line) != 0 || this->countSpaces(line) != 0)
            this->syntax_error();
        std::stringstream ss(line);
        int number;
        ss>>number;
        if(ss.fail() || number > 255||number < 0){
            std::cout<<"bad ip adress"<<std::endl;
            exit(0);
        }
        ++part_count;
    }
    if (part_count != 4 || value[value.length()-1] == '.')
        this->syntax_error();
    this->shema[i].set_host(value);
}

void config::pars_error(std::string line, int i)
{
    error _erro;
    int number;
    std::stringstream ss(line.substr(6, line.find(':') - 6));
    ss>>number;

    _erro.number = number;
    _erro.path = line.substr(line.find(':') + 1);
    if(this->countFinSpaces(_erro.path) != 0 || this->countSpaces(_erro.path) != 1)
        this->syntax_error();
     _erro.path =  _erro.path.substr(1);
    this->shema[i].errors_page.push_back(std::make_pair(_erro.number, _erro.path));
}

void config::pars_methode_location(std::string &value,int &index)
{
    value = value.substr(2,value.size()-3);
    std::stringstream a(value);
    std::string line;
    while(std::getline(a,line,',')){
        this->methode_allowed(line);
        if(this->countFinSpaces(line) !=0 || this->countSpaces(line) != 0)
            this->syntax_error();
        this->shema[index].locations[index_location].allow_methods.push_back(line);
    }
}

void config::pars_index(std::string &value,std::vector<std::string>&arr)
{
    if(this->f_location != 2)
    {
        if(value[0] != '[' || value[value.length()-1] != ']')
            this->syntax_error();
        value = value.substr(1,value.size() - 2);
    }
    else
    {
        if(value[1] != '[' || value[value.length()-1] != ']')
            this->syntax_error();
        value = value.substr(2,value.size() - 3);
    }
    std::stringstream a(value);
    std::string line;
    while(std::getline(a,line,','))
    {
        if(this->countFinSpaces(line) !=0 || this->countSpaces(line) != 0)
            this->syntax_error();
        arr.push_back(line);
    }
}

void config::locations(std::string name ,std::string value, int i)
{
    this->valid_value(value);
    if(name == "allow_methods")
        pars_methode_location(value,i);
    if(name == "autoindex")
    {
        if(value.substr(1) ==  "true")
            this->shema[i].locations[index_location].autoindex = 1;
    }
    if(name == "root")
        this->shema[i].locations[index_location]._root = value.substr(1);
    if(name == "index")
        this->pars_index(value,this->shema[i].locations[index_location].index);
    if(name == "upload")
    {
        if(value.substr(1) ==  "true")
            this->shema[i].locations[index_location].upload = 1;
    }
    if(name == "cgi")
    {
        if(value.substr(1) ==  "true")
            this->shema[i].locations[index_location].cgi = 1;
    }
    if(name == "upload_path") {
        this->shema[i].locations[index_location].Upload_Path = value.substr(1);
    }
    if(name == "cgi_path")
        this->pars_index(value,this->shema[i].locations[index_location].cgi_path);
    if(name == "cgi_ext")
        this->pars_index(value,this->shema[i].locations[index_location].cgi_ext);
    if(name == "return")
    {
        if(value[1] != '[' || value[value.length()-1] != ']')
            this->syntax_error();
        value = value.substr(2,value.size() - 3);
        std::stringstream a(value);
        std::string line;
        int j = 0;
        std::string c;
        while(std::getline(a,line,','))
        {
            if(j == 0)
                c = line;
            if(j == 1)
            {
                std::stringstream ss(c);
                int number;
                ss>>number;
                this->shema[i].locations[index_location]._to_redirct.push_back(std::make_pair(number, line));
            }
            if(this->countFinSpaces(line) !=0 || this->countSpaces(line) != 0 || j > 1)
                this->syntax_error();
            j++;
        }
    }
}

void config::flag_location(std::string name ,int i)
{
    if(name == "locations"){
        this->f_location = 2;
        return ;
    }
    if(this->f_location == 2){
        if(name[0] == '/'){
            index_location++;
            location l;
            this->shema[i].locations.push_back(l);
            this->shema[i].locations[index_location].path_location = name;
        }
        else
            this->f_location = 0;
    }
}
bool config::is_digit(std::string size)
{
    for (size_t i = 0; i < size.length(); ++i) 
    {
        if (!isdigit(size[i]))
            return false;
    }
    return true;
}
void config::par_objet_not_location(std::string name, std::string line,int i, size_t end)
{
    std::string value;
    if(name == "server_name" || name == "host" || name == "root" || name == "index"|| name == "max_body_size"){
        value = line.substr(end + 1);
        if(this->countFinSpaces(value) != 0)
                this->syntax_error();
        if(this->countSpaces(value) != 1)
            this->syntax_error();
        value = value.substr(1);
        if(name == "server_name")
            this->pars_index(value,this->shema[i].server_names);
        if(name == "host")
            this->pars_host(value, i);
        if(name == "root")
            this->shema[i].set_root(value);
        if(name == "index")
            this->pars_index(value,this->shema[i].index);
        if(name == "max_body_size"){

            if(!is_digit(value))
                syntax_error();
            std::stringstream a(value);
            size_t number;
            a>>number;
            this->shema[i].set_max_size(number);
        }
    }
}
void config::pars_objet(std::string line,int i){

    size_t end = line.find(':', 0);
    if (end == std::string::npos) {
        end = line.length();
    }
    std::string name = line.substr(4, end - 4);
    if(this->countFinSpaces(name) != 0 || this->countSpaces(name) != 0)
            this->syntax_error();
     par_objet_not_location(name, line, i, end);
     if(name ==  "error_page"){
        this->f_location = 0;
        this->flag_error = 1;
        return ;
    }
    this->flag_location(name ,i);
}

void config::pars_element(std::string line,int i){
    size_t end = line.find(':', 0);
    if (end == std::string::npos) {
        syntax_error();
    }
    std::string name = line.substr(6, end - 6);
    std::string value = line.substr(end + 1);
    if(this->flag_error == 1 && this->f_location != 2)
        this->pars_error(line,i);
    if(this->f_location == 2)
        this->locations(name,value,i);
}

void config::pars_data(std::string line, int i) {

    if(this->objet == 1)
        this->pars_objet(line,i);
    if(this->element == 1)
        this->pars_element(line,i);
}