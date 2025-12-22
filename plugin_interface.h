#pragma once

#include <type_traits>
class IPlugin {
public:
  IPlugin() {};
  virtual ~IPlugin() {}
  
  virtual void initialize() = 0;
  virtual void start() = 0;
  virtual void stop() = 0;

};

namespace {
  template<typename PLUGIN_TYPE>
  IPlugin* create_plugin() {
    static_assert(std::is_base_of_v<IPlugin, PLUGIN_TYPE>, 
      "PLUGIN_TYPE must derive from IPlugin");
    return new PLUGIN_TYPE();
  }

  
}
