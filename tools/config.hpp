/**
 *
 *  @Author: Soldy
 *  @Email: soldy@gidigi.com
 *  @desc: Config globalizer:
 *  Help to configure a single call and then
 *  make it globally accessible.
**/

#ifndef __PEGAITIVARN_TOOL_CONFIG
#define __PEGAITIVARN_TOOL_CONFIG
#include <string>
#include <memory>
#include <map>
#include "../buffer/config.hpp"

namespace pai_config{
    const std::shared_ptr<pai_buffer::Config> conf(std::make_shared<pai_buffer::Config>());

    void map (
      std::map<std::string, std::string> map_
    ){
        conf->map(map_);
    };
    std::map<std::string, std::string> map(){
        return pai_config::conf->map();
    };
    std::string get (const std::string & name_){
        return pai_config::conf->get(
          name_
        );
    };
    std::string get (const std::string & name_, const std::string & def_){
        return pai_config::conf->get(
          name_,
          def_
        );
    };
    int getInt (const std::string & name_, const int & def_ = 0){
        return pai_config::conf->getInt(
          name_,
          def_
        );
    };
};


#endif
