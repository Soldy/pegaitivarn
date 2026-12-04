#ifndef __PEGAITIVARN_BUFFER_CONFIG
#define __PEGAITIVARN_BUFFER_CONFIG
#include <string>
#include <atomic>
#include <map>


namespace pai_buffer {
    class Config {
      private:
        std::map<std::string, std::string> db;
        std::atomic_bool _muttable = false;
        std::atomic_bool _set = false;
      public:
        Config(const bool muttable_ = false){
            this->_muttable = muttable_;
        };
        ~Config(){
            this->db.clear();
        };
        std::string get (const std::string name_){
            return this->db[name_];
        };
        std::string get (const std::string name_, const std::string def_){
            if(this->db[name_] == "")
               return def_;
            return this->db[name_];
        };
        int getInt (const std::string name_, const int def_ = 0){
            if(this->db[name_] == "")
               return def_;
            return std::stoi(this->db[name_]);
        };
        void set (
          const std::string & name_,
          const std::string val_
        ){
            if (this->_muttable == true)
                this->db[name_] = val_;
        };
        void map (
            std::map<std::string, std::string> map_
        ){
            bool first = false;
            if (this->_set == false && this->_muttable == false){
                this->_muttable = true;
                first = true;
            }
            for(auto const & [name, val] : map_){
                this->_set = true;
                this->set(
                    name,
                    val
                );
            }
            if (first == true){
                this->_muttable = false;
            }

        };
        std::map<std::string, std::string> map(){
            std::map<std::string, std::string> out;
            for(auto const & [name, val] : this->db)
                out[name] = val;
            return out;
        };
    };
};

#endif
