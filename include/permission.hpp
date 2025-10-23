#pragma once
#include<iostream>
#include <unistd.h>
#include <sys/stat.h>
class permission
{
    public:
        static bool check_permission(std::string &path);
        static bool found_dir_file(std::string &path);
};