/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpResponse.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 15:50:16 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/03/09 20:42:38 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <map>
#include <fstream> 
#include <sstream>  
#include <ctime>  
#include <cstring>
#include <unistd.h>  
#include<vector>

class Client;
class HttpResponse {
public:
    std::string                         http_v;
    int                                 statusCode;
    std::string                         statusMessage;
    std::string                         first_line;
    double                              contente_size;
    std::string                         C_type;
    std::string                         body;
    std::map<std::string, std::string>  headers;
    std::map<std::string,std::string>   content_Type;
    bool                                file_opened;
    bool                                file_opened_h;
    std::string                         headers_send;
    std::string                         path;
    std::ifstream                       *file;
    bool                                flag_header;
    bool                                initial_header;
    std::stringstream                   *ss;
    HttpResponse();
    HttpResponse(int statusCode, std::string statusMessage);
    HttpResponse(const HttpResponse& obj);
    HttpResponse& operator=(const HttpResponse& obj);
    ~HttpResponse();

    void response_format_final(Client &client);
    void send_response(Client &client,std::string &bufer);
    void send_line_headers(Client &client);
    void send_body(Client &client);
    void generate_first_line(Client& client);
    void generate_headers(Client &client);
    void remove_file(Client &client);
    void gen_body_error(Client & Client);
    std::string generate_name_file(Client &client);
};
