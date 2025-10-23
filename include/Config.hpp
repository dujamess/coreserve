#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>
#include <vector>
#include <deque>
#include <list>
#include<map>
#include "Data_server.hpp"
extern int index_location;
class data_server;
class config
{
    public:
        std::vector<data_server> shema;
        bool                flag;
        bool                depar;
        int                 objet;
        int                 element;
        int                 f_location;
        int                 flag_error;
        config();
        void _getline(std::ifstream &file);
        std::size_t countSpaces(const std::string& str);
        std::size_t countFinSpaces(const std::string& str);
        void methode_allowed(std::string line);
        void inisial_swerver(std::string line, int &i);
        void syntax_error();
        void pars_objet(std::string line,int i);
        void pars_element(std::string line,int i);
        void pars_data(std::string line, int i);
        void pars_host(std::string value, int i);
        void pars_error(std::string value, int i);
        void pars_index(std::string &value,std::vector<std::string> &arr);
        void locations(std::string name ,std::string value, int i);
        void pars_methode_location(std::string &value,int &index);
        void valid_value(std::string value);
        void flag_location(std::string name, int i);
        void par_objet_not_location(std::string name, std::string line,int i, size_t end);
        void print_all();
        bool is_digit(std::string size);
        void valid_upload(int i);
        void double_location(int i);
        void argument_server_valid(int i);
        void check_double_server(int i);
        bool has_common_server_name(int i, int j);
        class _exception: public std::exception
        {
            public:
                virtual const char* what() const throw()
                {
                    return "Error config file";
                }
        };
};
