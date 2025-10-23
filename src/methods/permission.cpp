#include "../../include/permission.hpp"

bool permission::check_permission(std::string &path)
{
    if(access(path.c_str(), R_OK) == 0)
        return false;
    return true;
}
bool permission::found_dir_file(std::string &path)
{
    struct stat path_stat;
    if(stat(path.c_str(),&path_stat) != 0){
        return false;
    }
    return true;
}