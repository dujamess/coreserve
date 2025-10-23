/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpRequest.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 09:23:30 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/02/22 09:23:31 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/HttpRequest.hpp"
#include "../../include/HttpResponse.hpp"

HttpRequest::HttpRequest() {
    buffer = "";
    method = "";
    path = "";
    http_v = "";
    header_done = false;
    content_lenght = 0;
}

HttpRequest::~HttpRequest() {
}

void HttpRequest::append_buffer(char *req_part, int size) {
    buffer.append(req_part, size);
}

void HttpRequest::parser() {
    size_t header_end = buffer.find("\r\n\r\n");
    if (header_end == std::string::npos) {
        return;
    }
    
    std::stringstream ss(buffer.substr(0, header_end));
    std::string header_req = ss.str();
    if (header_req.size() >= 8192) {
        throw HttpResponse(431, "Request Header Fields Too Large");
    }
    std::string line;

    ss >> method >> line >> http_v;
    path = line;
    size_t markindex = line.find("?");
    if (markindex != std::string::npos) {
        path = line.substr(0, markindex);
        queries = line.substr(markindex+1, line.size());
    }
    std::getline(ss, line);
    
    while (std::getline(ss, line) && !line.empty() && line != "\r") {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        size_t index = line.find(':');
        std::string key = line.substr(0, index);
        std::string value = line.substr(index+2, line.size());
        headers[key] = value;
    }
    
    std::string body = buffer.substr(header_end + 4);
    buffer = body;
    header_done = true;
}

std::string &HttpRequest::get_buf() {
    return buffer;
}

void HttpRequest::printvalue() {
    std::cout<< method << " | " << path << " | " << queries << " | " << http_v << std::endl;

    for (std::map<std::string, std::string>::iterator it = headers.begin(); it != headers.end(); it++) {
        std::cout << it->first << ": " << it->second << std::endl;
    }
}

bool HttpRequest::get_header_status() {
    return header_done;
}

std::string HttpRequest::getheader(std::string key) {
    return headers[key];
}

std::string HttpRequest::get_hostname() {
    std::string host = getheader("Host");
    std::string nameserver;
    if (!host.empty()) {
        size_t index = host.find(":");
        if (index != std::string::npos) {
            nameserver = host.substr(0, index);
        } else {
            nameserver = host;
        }
    }
    return nameserver;
}

void HttpRequest::badrequest_check() {
    std::string all_methods[] = {"GET", "HEAD", "POST", "PUT", "DELETE", "CONNECT", "OPTIONS", "TRACE", "PATCH"};
    std::string host = getheader("Host");
    if (method.empty() || host.empty())
        throw HttpResponse(400, "Bad request");
    
    bool method_valid = false;
    for (size_t i = 0; i < 9; ++i) {
        if (method == all_methods[i]) {
            method_valid = true;
            break;
        }
    }
    if (!method_valid)
        throw HttpResponse(400, "Bad request");
    
    std::string nameserver;
    std::string port;
    size_t index = host.find(":");
    if (index != std::string::npos) {
        nameserver = host.substr(0, index);
        port = host.substr(index + 1);
    } else {
        nameserver = host;
    }
    
    if (!nameserver.empty() && nameserver.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-") != std::string::npos)
        throw HttpResponse(400, "Bad request");
    if (!port.empty() && port.find_first_not_of("0123456789") != std::string::npos)
        throw HttpResponse(400, "Bad request");
    std::map<std::string, std::string>::iterator it = this->headers.find("Content-Length");
    if (it != this->headers.end()) {
        std::string cont_len = it->second;
        if (cont_len.empty() || cont_len.find_first_not_of("0123456789") != std::string::npos) {
            throw HttpResponse(400, "Bad request");
        } else {
            std::stringstream ss;
            ss << cont_len;
            ss >> content_lenght;
        }
    }
    std::string con_type = getheader("Connection");
    // if (con_type.empty() || (con_type != "keep-alive" && con_type != "close")) {
    //     throw HttpResponse(400, "Bad request");
    // }
    this->connection_type = con_type;
}

void HttpRequest::checkreqHeader() {
    badrequest_check();
    if (method != "GET" && method != "POST" && method != "DELETE") {
        throw HttpResponse(501, "Not Implemented");
    }
    if (path.size() > 2048)
        throw HttpResponse(414, "Request-URI Too Large");
    if (http_v != "HTTP/1.1")
        throw HttpResponse(505, "HTTP Version Not Supported");
}

std::string HttpRequest::get_path() {
    return path;
}

std::string HttpRequest::get_method() {
    return method;
}

size_t HttpRequest::get_content_lenght()
{
    return content_lenght;
}

void HttpRequest::clear_buf()
{
    buffer.clear();
}
std::string HttpRequest::get_http(){
    return this->http_v;
}
std::string& HttpRequest::get_queries()
{
    return this->queries;
}

std::map<std::string, std::string> &HttpRequest::get_headers()
{
    return this->headers;
}
