/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PostMethod.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mouzerzo <mouzerzo@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 20:09:33 by mouzerzo          #+#    #+#             */
/*   Updated: 2025/04/24 19:49:24 by mouzerzo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include "HttpMethod.hpp"
#include <fstream>
#include <map>
#include <sys/time.h>
#include <vector>
#include <algorithm>
#include <cstring>

class PostMethod : public HttpMethod {
private:
    enum MultipartParseState {
        SEEKING_BOUNDARY,
        READING_HEADERS,
        READING_CONTENT,
        FINISHED
    };
    std::string file_name;
    std::fstream *body;
    std::fstream *multipart_file;
    size_t read_bytes;
    bool reading_chunk_size;
    size_t current_chunk_size;
    std::string boundary;
    MultipartParseState part_state;
    std::map<std::string, std::string> multipart_headers;
    std::map<std::string, std::string> mimeMap;
    std::vector<std::string> filenames;

public:
    PostMethod();
    ~PostMethod();
    PostMethod(const PostMethod& obj);
    PostMethod& operator=(const PostMethod& obj);
    HttpMethod* clone() const;
    void method_process(Client &client);
    void content_lenght(Client &client);
    std::string file_name_gen(Client &client);
    void file_path_check(Client &client, std::fstream* file_to_open);
    std::string get_file_ext(Client &client);
    void chunked_process(Client &client);
    void hex_to_int(std::string &hexa_line);
    void fill_response(Client &client);
    void files_errors();
    void check_path(Client &client);
};
