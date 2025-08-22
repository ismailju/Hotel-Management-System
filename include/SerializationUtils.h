#ifndef SERIALIZATIONUTILS_H
#define SERIALIZATIONUTILS_H

#include <fstream>
#include <string>
#include <vector>

class SerializationUtils {
public:
    // Template: Primitives (int, double, bool, etc.)
    template<typename T>
    static void writePrimitive(std::ofstream& file, const T& value);

    template<typename T>
    static void readPrimitive(std::ifstream& file, T& value);

    // String
    static void writeString(std::ofstream& file, const std::string& str);
    static void readString(std::ifstream& file, std::string& str);

    // Vector
    template<typename T>
    static void writeVector(std::ofstream& file, const std::vector<T>& vec);

    template<typename T>
    static void readVector(std::ifstream& file, std::vector<T>& vec);

    // Specialized for vector<string>
    static void writeStringVector(std::ofstream& file, const std::vector<std::string>& vec);
    static void readStringVector(std::ifstream& file, std::vector<std::string>& vec);
};

#endif
