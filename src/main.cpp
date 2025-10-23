/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/16 03:30:47 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/03/06 16:54:16 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Server.hpp"


int main(int ac, char **av)
{
    if(ac > 2)
    {
        std::cout<<"error number argument"<<std::endl;
        exit(1);
    }
    std::string extention;
    if(ac == 1)
        extention = "config_files/default.yaml";
    else
        extention = av[1];
    size_t index = extention.find_last_of('.');
    if ((index != std::string::npos && extention.find("yaml", index + 1) == std::string::npos) || index == std::string::npos) {
        std::cerr << "error in the extention" << std::endl;
        exit(EXIT_FAILURE);
    }
    std::ifstream file(extention.c_str(), std::ios::ate);
    if(file.tellg() == 0)
        return 0;
    if (!file || file.tellg() == 0) {
        std::cout << "error open configue file" << std::endl;
        exit(0);
    }   
    file.seekg(0); 
    config a;
    a._getline(file);
    Server server(a.shema);
    
    server.run_servers(a.shema);
}
