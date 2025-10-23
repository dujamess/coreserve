/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PostMethod.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 20:14:52 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/25 02:51:00 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/PostMethod.hpp"
#include "../../include/Client.hpp"

PostMethod::PostMethod()
{
    read_bytes = 0;
    current_chunk_size = 0;
    reading_chunk_size = true;
    part_state = SEEKING_BOUNDARY;
    body = new std::fstream();
    multipart_file = new std::fstream();
    if (mimeMap.empty())
    {
        mimeMap["audio/aac"] = ".aac";
        mimeMap["application/x-abiword"] = ".abw";
        mimeMap["image/apng"] = ".apng";
        mimeMap["application/x-freearc"] = ".arc";
        mimeMap["image/avif"] = ".avif";
        mimeMap["video/x-msvideo"] = ".avi";
        mimeMap["application/vnd.amazon.ebook"] = ".azw";
        mimeMap["application/octet-stream"] = ".bin";
        mimeMap["image/bmp"] = ".bmp";
        mimeMap["application/x-bzip"] = ".bz";
        mimeMap["application/x-bzip2"] = ".bz2";
        mimeMap["application/x-cdf"] = ".cda";
        mimeMap["application/x-csh"] = ".csh";
        mimeMap["text/css"] = ".css";
        mimeMap["text/csv"] = ".csv";
        mimeMap["application/msword"] = ".doc";
        mimeMap["application/vnd.openxmlformats-officedocument.wordprocessingml.document"] = ".docx";
        mimeMap["application/vnd.ms-fontobject"] = ".eot";
        mimeMap["application/epub+zip"] = ".epub";
        mimeMap["application/gzip"] = ".gz";
        mimeMap["application/x-gzip"] = ".gz";
        mimeMap["image/gif"] = ".gif";
        mimeMap["text/html"] = ".html";
        mimeMap["image/vnd.microsoft.icon"] = ".ico";
        mimeMap["text/calendar"] = ".ics";
        mimeMap["application/java-archive"] = ".jar";
        mimeMap["image/jpeg"] = ".jpg";
        mimeMap["text/javascript"] = ".js";
        mimeMap["application/json"] = ".json";
        mimeMap["application/ld+json"] = ".jsonld";
        mimeMap["audio/midi"] = ".mid";
        mimeMap["audio/x-midi"] = ".mid";
        mimeMap["text/javascript"] = ".mjs";
        mimeMap["audio/mpeg"] = ".mp3";
        mimeMap["video/mp4"] = ".mp4";
        mimeMap["video/mpeg"] = ".mpeg";
        mimeMap["application/vnd.apple.installer+xml"] = ".mpkg";
        mimeMap["application/vnd.oasis.opendocument.presentation"] = ".odp";
        mimeMap["application/vnd.oasis.opendocument.spreadsheet"] = ".ods";
        mimeMap["application/vnd.oasis.opendocument.text"] = ".odt";
        mimeMap["audio/ogg"] = ".oga";
        mimeMap["video/ogg"] = ".ogv";
        mimeMap["application/ogg"] = ".ogx";
        mimeMap["audio/ogg"] = ".opus";
        mimeMap["font/otf"] = ".otf";
        mimeMap["image/png"] = ".png";
        mimeMap["application/pdf"] = ".pdf";
        mimeMap["application/x-httpd-php"] = ".php";
        mimeMap["application/vnd.ms-powerpoint"] = ".ppt";
        mimeMap["application/vnd.openxmlformats-officedocument.presentationml.presentation"] = ".pptx";
        mimeMap["application/vnd.rar"] = ".rar";
        mimeMap["application/rtf"] = ".rtf";
        mimeMap["application/x-sh"] = ".sh";
        mimeMap["image/svg+xml"] = ".svg";
        mimeMap["application/x-tar"] = ".tar";
        mimeMap["image/tiff"] = ".tiff";
        mimeMap["video/mp2t"] = ".ts";
        mimeMap["font/ttf"] = ".ttf";
        mimeMap["text/plain"] = ".txt";
        mimeMap["application/vnd.visio"] = ".vsd";
        mimeMap["audio/wav"] = ".wav";
        mimeMap["audio/webm"] = ".weba";
        mimeMap["video/webm"] = ".webm";
        mimeMap["image/webp"] = ".webp";
        mimeMap["font/woff"] = ".woff";
        mimeMap["font/woff2"] = ".woff2";
        mimeMap["application/xhtml+xml"] = ".xhtml";
        mimeMap["application/vnd.ms-excel"] = ".xls";
        mimeMap["application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"] = ".xlsx";
        mimeMap["application/xml"] = ".xml";
        mimeMap["text/xml"] = ".xml";
        mimeMap["application/vnd.mozilla.xul+xml"] = ".xul";
        mimeMap["application/zip"] = ".zip";
        mimeMap["application/x-zip-compressed"] = ".zip";
        mimeMap["video/3gpp"] = ".3gp";
        mimeMap["audio/3gpp"] = ".3gp";
        mimeMap["video/3gpp2"] = ".3g2";
        mimeMap["audio/3gpp2"] = ".3g2";
        mimeMap["application/x-7z-compressed"] = ".7z";
    }
}

PostMethod::PostMethod(const PostMethod& obj) : HttpMethod(obj) {
    if (obj.body) {
        this->body = new std::fstream();
    }
    if (obj.multipart_file) {
        this->multipart_file = new std::fstream();
    }
    // this->body = obj.body;
    // this->multipart_file = obj.multipart_file;
    this->read_bytes = obj.read_bytes;
    this->current_chunk_size = obj.current_chunk_size;
    this->reading_chunk_size = obj.reading_chunk_size;
    this->boundary = obj.boundary;
    this->part_state = obj.part_state;
    // this->filenames = obj.filenames;
    this->mimeMap = obj.mimeMap;
    this->file_name = obj.file_name;
    this->multipart_headers = obj.multipart_headers;
}

PostMethod& PostMethod::operator=(const PostMethod& obj) {
    if (this != &obj) {
        if (obj.body) {
            this->body = new std::fstream();
        }
        if (obj.multipart_file) {
            this->multipart_file = new std::fstream();
        }
        // this->body = obj.body;
        // this->multipart_file = obj.multipart_file;
        this->read_bytes = obj.read_bytes;
        this->current_chunk_size = obj.current_chunk_size;
        this->reading_chunk_size = obj.reading_chunk_size;
        this->boundary = obj.boundary;
        this->part_state = obj.part_state;
        // this->filenames = obj.filenames;
        this->mimeMap = obj.mimeMap;
        this->file_name = obj.file_name;
        this->multipart_headers = obj.multipart_headers;
    }
    return *this;
}

PostMethod::~PostMethod()
{
    if (body != NULL) {
        body->close();
        delete body;
    }
    
    if (multipart_file != NULL) {
        multipart_file->close();
        delete multipart_file;
    }
}

HttpMethod* PostMethod::clone() const {
    return new PostMethod(*this);
}

void PostMethod::method_process(Client &client)
{
    std::string transfer_Encoding;
    std::string content_Length;

    if (!client.get_location().upload) {
        throw HttpResponse(403, "Forbidden");
    }

    transfer_Encoding = client.get_request().getheader("Transfer-Encoding");
    if (!transfer_Encoding.empty() && transfer_Encoding == "chunked")
    {
        file_path_check(client, this->body);
        chunked_process(client);
    }
    else
    {
        if (client.get_request().get_content_lenght() > client.get_server().get_max_size()) {
            throw HttpResponse(413, "Content Too Large");
        }
        // if (isMultipartFormData(client))
        // {
        //     if (!this->multipart_file->is_open()) {
        //         file_path_check(client, this->multipart_file);
        //     }
        //     multipart_process(client);
        // }
        // else
        // {
        file_path_check(client, this->body);
        content_lenght(client);
        // }
    }
    if (client.get_reading_done()) {
        check_path(client);
        if (!client._cgi)
            fill_response(client);
    }
}

void PostMethod::content_lenght(Client &client)
{
    if (read_bytes < static_cast<size_t>(client.get_request().get_content_lenght()))
    {
        body->write(client.get_request().get_buf().c_str(), client.get_request().get_buf().size());
        read_bytes += client.get_request().get_buf().size();
        client.get_request().clear_buf();
    }
    if (read_bytes >= static_cast<size_t>(client.get_request().get_content_lenght()))
    {
        body->close();
        client.set_reading_done(true);
        // fill_response(client);
    }
}

std::string PostMethod::file_name_gen(Client &client)
{
    struct timeval tv;
    if (gettimeofday(&tv, NULL) == -1) {
        HttpResponse res(500, "Internal Server Error");
        client.set_response(res);
        client.set_reading_done(true);
    }

    std::stringstream ss;
    ss << "file_" << (tv.tv_sec * 1000000) + tv.tv_usec << "_" << client.get_socket_fd();

    return ss.str();
}

void PostMethod::file_path_check(Client &client, std::fstream* file_to_open)
{
    std::string upload_path = client.get_location().Upload_Path;

    if (upload_path.empty()){
        throw HttpResponse(403, "Forbidden");
    }
    file_name = upload_path;
    size_t index = file_name.find_last_of("/");
    if (index != std::string::npos && index != file_name.size() - 1)
        file_name.append("/");
    file_name.append(file_name_gen(client));
    file_name.append(get_file_ext(client));

    if (!file_to_open->is_open())
    {
        file_to_open->open(file_name.c_str(), std::ios::out);
        if (!file_to_open->is_open())
        {
            files_errors();
        }
        client.get_uploded_filenames().push_back(file_name);
    }
}

std::string PostMethod::get_file_ext(Client &client)
{
    std::string ext;
    std::string key;
    std::string content_type;

    ext = ".bin";
    content_type = client.get_request().getheader("Content-Type");
    size_t index = content_type.find(";");
    if (index != std::string::npos)
        key = content_type.substr(0, index);
    else
        key = content_type;

    ext = mimeMap[key];
    return ext;
}

void PostMethod::chunked_process(Client &client)
{
    size_t crlf_pos;

    std::string &buffer = client.get_request().get_buf();
    while (!buffer.empty())
    {
        if (reading_chunk_size)
        {
            crlf_pos = buffer.find("\r\n");
            if (crlf_pos != std::string::npos)
            {
                std::string hexa_line = buffer.substr(0, crlf_pos);
                hex_to_int(hexa_line);
                read_bytes += current_chunk_size;
                if (read_bytes > client.get_server().get_max_size()) {
                    body->close();
                    std::remove(file_name.c_str());
                    throw HttpResponse(413, "Content Too Large");
                }
                buffer.erase(0, crlf_pos + 2);
                if (current_chunk_size == 0) {
                    body->close();
                    if (buffer.size() >= 2 && buffer.substr(0, 2) == "\r\n")
                    {
                        buffer.erase(0, 2);
                    }
                    client.set_reading_done(true);
                    // fill_response(client);
                }
                reading_chunk_size = false;
            }
            else
                break;
        }
        if (!reading_chunk_size)
        {
            if (buffer.size() <= current_chunk_size)
            {
                body->write(buffer.c_str(), buffer.size());
                current_chunk_size -= buffer.size();
                client.get_request().clear_buf();
            }
            else
            {
                std::string body_part = buffer.substr(0, current_chunk_size);
                body->write(body_part.c_str(), body_part.length());
                // check this to avoid error
                buffer.erase(0, current_chunk_size + 2);
                current_chunk_size = 0;
                reading_chunk_size = true;
            }
        }
    }
}

void PostMethod::hex_to_int(std::string &hexa_line)
{
    size_t size = 0;
    for (size_t i = 0; i < hexa_line.size(); ++i)
    {
        char c = hexa_line[i];
        size = size * 16 + (isdigit(c) ? c - '0' : tolower(c) - 'a' + 10);
    }
    current_chunk_size = size;
}

void PostMethod::fill_response(Client &client)
{

    HttpResponse& response = client.get_response();
    client.set_reading_done(true);
    response.statusCode = 201;
    response.statusMessage = "Created";
    response.C_type = "application/json";
    std::string tmp_file_name = "/tmp/" + file_name_gen(client) + ".json";
    std::fstream file_to_save_response;
    file_to_save_response.open(tmp_file_name.c_str(), std::ios::out);
    if (!file_to_save_response)
    {
        files_errors();
    }
    std::string location_path = client.get_location().path_location;
    if (location_path[location_path.length() - 1] != '/')
        location_path.append("/");
    for (std::vector<std::string>::iterator it = client.get_uploded_filenames().begin(); it != client.get_uploded_filenames().end(); it++) {
        size_t index = (*it).find_last_of("/");
        std::string user_path = (*it).substr(index+1, (*it).length());
        file_to_save_response.write("{\n", 2);
        file_to_save_response.write("\"message\": \"File uploaded successfully.\",\n", 42);
        file_to_save_response.write("\"url\": \"", 8);
        file_to_save_response.write(user_path.c_str(), user_path.length());
        file_to_save_response.write("\",\n", 3);
        file_to_save_response.write("}\n", 2);
    }
    file_to_save_response.write("\r\n", 2);
    file_to_save_response.close();
    response.path = tmp_file_name;
}

void PostMethod::files_errors()
{
    if (errno == ENOSPC)
        throw HttpResponse(507, "Insufficient Storage");
    throw HttpResponse(500, "Internal Server Error");
}

void PostMethod::check_path(Client &client)
{
    std::string path = client.get_location().full_path;
    struct stat path_stat;

    if (stat(path.c_str(), &path_stat) != 0)
        throw HttpResponse(404, "Not Found");

    if (S_ISDIR(path_stat.st_mode)){
        size_t index = path.find_last_of('/');
        if (index != std::string::npos && index != path.size() - 1)
            path.append("/");
        std::string full_path;
        for (std::vector<std::string>::iterator it = client.get_location().index.begin(); it != client.get_location().index.end(); it++) {
            full_path = path + *it;
            if (stat(full_path.c_str(), &path_stat) == 0 && S_ISREG(path_stat.st_mode)) {
                if (client.is_cgi(full_path)) {
                    client._cgi->CGI_handler(client);
                    return ;
                }
            }
        }
    }
    if (client.is_cgi(path))
    {
        client._cgi->CGI_handler(client);
    }
}
