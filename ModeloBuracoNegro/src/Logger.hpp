#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <string>

namespace ModeloBuracoNegro {
    class Logger {
    public:
        static void info(const std::string& msg) {
            std::cout << "[INFO] " << msg << std::endl;
        }
        
        static void aviso(const std::string& msg) {
            std::cout << "[AVISO] " << msg << std::endl;
        }
        
        static void erro(const std::string& msg) {
            std::cerr << "[ERRO] " << msg << std::endl;
        }
    };
}

#endif
