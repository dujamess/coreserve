/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpResponse.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 15:50:04 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/24 17:00:44 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/HttpResponse.hpp"
#include "../../include/Client.hpp"

HttpResponse::HttpResponse()
{
    file = new std::ifstream();
    ss = new std::stringstream();
    http_v = "HTTP/1.1";
    file_opened = false;
    flag_header = false;
    initial_header = false;
}

HttpResponse::HttpResponse(int statusCode, std::string statusMessage)
{
    file = new std::ifstream();
    ss = new std::stringstream();
    this->statusCode = statusCode;
    this->statusMessage = statusMessage;
    file_opened = false;
    flag_header = false;
    initial_header = false;
    http_v = "HTTP/1.1";
}

HttpResponse::HttpResponse(const HttpResponse &obj)
{
    this->http_v = obj.http_v;
    this->statusCode = obj.statusCode;
    this->statusMessage = obj.statusMessage;
    this->first_line = obj.first_line;
    this->contente_size = obj.contente_size;
    this->C_type = obj.C_type;
    this->body = obj.body;
    this->headers = obj.headers;
    this->content_Type = obj.content_Type;
    this->file_opened = obj.file_opened;
    this->file_opened_h = obj.file_opened_h;
    this->headers_send = obj.headers_send;
    this->path = obj.path;
    this->file = new std::ifstream();
    this->flag_header = obj.flag_header;
    this->initial_header = obj.initial_header;
    this->ss = new std::stringstream();
}

HttpResponse &HttpResponse::operator=(const HttpResponse &obj)
{
    if (this != &obj)
    {
        delete file;
        delete ss;

        this->http_v = obj.http_v;
        this->statusCode = obj.statusCode;
        this->statusMessage = obj.statusMessage;
        this->first_line = obj.first_line;
        this->contente_size = obj.contente_size;
        this->C_type = obj.C_type;
        this->body = obj.body;
        this->headers = obj.headers;
        this->content_Type = obj.content_Type;
        this->file_opened = obj.file_opened;
        this->file_opened_h = obj.file_opened_h;
        this->headers_send = obj.headers_send;
        this->path = obj.path;
        this->file = new std::ifstream();
        this->flag_header = obj.flag_header;
        this->initial_header = obj.initial_header;
        this->ss = new std::stringstream();
    }
    return *this;
}

HttpResponse::~HttpResponse()
{
    delete file;
    delete ss;
}

void HttpResponse::generate_headers(Client &client)
{
    std::ifstream file(client.get_response().path.c_str(), std::ios::binary);
    if (file)
    {
        file.seekg(0, std::ios::end);
        client.get_response().contente_size = file.tellg();
    }
    else
        client.get_response().contente_size = 0;
    std::stringstream ss;
    std::time_t t = std::time(0);
    struct tm *now = std::gmtime(&t);
    char buf[100];
    strftime(buf, sizeof(buf), "%a, %d %b %Y %H:%M:%S GMT", now);

    ss << static_cast<long long>(this->contente_size);
    if (this->headers.find("Content-Length") == this->headers.end())
        this->headers["Content-Length"] = ss.str();
    if (this->headers.find("Cache-Control") == this->headers.end())
        this->headers["Cache-Control"] = "no-cache";
    if (this->headers.find("Date") == this->headers.end())
        this->headers["Date"] = buf;
    if (this->headers.find("Content-type") == this->headers.end())
        this->headers["Content-type"] = this->C_type;
}

void HttpResponse::generate_first_line(Client &client)
{
    std::stringstream ss;
    ss << client.get_response().http_v << " " << client.get_response().statusCode << " " << client.get_response().statusMessage << "\r\n";
    client.get_response().first_line = ss.str();
}

void HttpResponse::response_format_final(Client &client)
{
    if (client.get_response().path.empty())
        gen_body_error(client);
    std::stringstream ss;
    generate_first_line(client);
    generate_headers(client);
    if (!client.get_response().flag_header)
    {
        send_line_headers(client);
    }
    else {
        send_body(client);
    }
}

void HttpResponse::send_response(Client &client, std::string &bufer)
{
    ssize_t size = send(client.get_socket_fd(), bufer.c_str(), bufer.length(), MSG_NOSIGNAL);
    if (size <= 0)
    {
        std::cerr << "error while sending" << std::endl;
        throw false;
    }
}

void HttpResponse::send_line_headers(Client &client)
{
    if (!client.get_response().initial_header)
    {
        *ss << client.get_response().first_line;
        for (std::map<std::string, std::string>::iterator it = client.get_response().headers.begin(); it != client.get_response().headers.end(); it++) {
            *ss << it->first << ": " << it->second << "\r\n";
        }
        *ss << "\r\n";
        client.get_response().initial_header = true;
    }
    int size = 1024;
    char buffer[size];
    ss->read(buffer, size);
    std::streamsize bytes_read = ss->gcount();
    if (bytes_read > 0)
    {
        std::string buf(buffer, bytes_read);
        send_response(client, buf);
    }
    if(bytes_read <=  0 || ss->eof()) {
        client.get_response().flag_header = true;
    }
}

void HttpResponse::send_body(Client &client)
{
    if (!file_opened)
    {
        file->open(client.get_response().path.c_str(), std::ios::out);
        // if (!file->is_open()){

        // }
        file_opened = true;
    }
    int taille = 1024;
    char buffer[taille];
    file->read(buffer, taille);
    std::streamsize bytes_read = file->gcount();
    if (bytes_read > 0)
    {
        std::string l(buffer, bytes_read);
        send_response(client, l);
    }
    if (bytes_read <= 0)
    {
        // remove(client.get_response().path.c_str());
        remove_file(client);
        client.set_response_sent(true);
    }
}
void HttpResponse::remove_file(Client &client)
{
    std::vector<std::string> vec = client.file_save;

    for(std::vector<std::string>::iterator it = vec.begin(); it != vec.end() ; it++)
    {
        std::string file = *it;
        remove(file.c_str());
    }
    if (client._cgi) {
        remove(client._cgi->out_file.c_str());
    }
}

void HttpResponse::gen_body_error(Client &client) {
    client.get_response().path = "/tmp/" + generate_name_file(client);

    std::fstream res_file;
    res_file.open(client.get_response().path.c_str(), std::ios::out);
    if (res_file.is_open()) {
        res_file.write("<!DOCTYPE html>\n", 16);
        res_file.write("<head>\n", 7);
        res_file.write("    <meta charset=\"UTF-8\">\n", 27);
        res_file.write(("    <title>" + client.get_response().statusMessage + "</title>\n").c_str(), 20 + client.get_response().statusMessage.length());
        res_file.write("</head>\n", 8);
        res_file.write("<body>\n", 7);
        std::stringstream ss;
        ss << client.get_response().statusCode << " " << client.get_response().statusMessage;
        std::string res = ss.str();
        res_file.write(("    <h1>" + res + "</h1>\n").c_str(), 14 + res.length());
        res_file.write("</body>\n", 8);
        res_file.write("</html>\n", 8);
    }
    res_file.close();
    client.get_response().C_type = "html";
}

std::string HttpResponse::generate_name_file(Client &client)
{
    struct timeval tv;
    if (gettimeofday(&tv, NULL) == -1) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        client.set_reading_done(true);
    }

    std::stringstream ss;
    ss << "file_" << (tv.tv_sec) + tv.tv_usec;
    return ss.str();
}
