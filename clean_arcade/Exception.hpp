#pragma once

#include <exception>
#include <string>


class Error : public std::exception
{
    protected:
        std::string errorMessage;
    public:
        Error(const std::string& message) : errorMessage(message) {}
        const char* what() const noexcept override { return errorMessage.c_str(); }
};

class ArgError : public Error {
    public:
        ArgError(const std::string& error) : Error(error) {}
};

class LibError : public Error {
    public:
        LibError(const std::string& error) : Error(error) {}
};
