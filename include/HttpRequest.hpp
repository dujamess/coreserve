/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpRequest.hpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 09:23:28 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/23 17:52:16 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <iostream>
#include <map>
#include <sstream>

class HttpRequest {
private:
    std::string buffer;
    std::string method;
    std::string path;
    std::string queries;
    std::string http_v;
    std::map<std::string, std::string> headers;
    bool header_done;
    size_t content_lenght;
    std::string connection_type;
public:
    HttpRequest();
    ~HttpRequest();
    void append_buffer(char *req_part, int size);
    void parser();
    std::string &get_buf();
    void printvalue();
    bool get_header_status();
    std::string getheader(std::string key);
    std::string get_hostname();
    void badrequest_check();
    void checkreqHeader();
    std::string get_path();
    std::string get_method();
    size_t get_content_lenght();
    void clear_buf();
    std::string get_http();
    std::string& get_queries();
    std::map<std::string, std::string>& get_headers();
};
