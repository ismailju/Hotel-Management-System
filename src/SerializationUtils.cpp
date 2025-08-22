#include "SerializationUtils.h"

// Template: Write primitive
template<typename T>
void SerializationUtils::writePrimitive(std::ofstream& file, const T& value) {
    file.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

template<typename T>
void SerializationUtils::readPrimitive(std::ifstream& file, T& value) {
    file.read(reinterpret_cast<char*>(&value), sizeof(T));
}

// String
void SerializationUtils::writeString(std::ofstream& file, const std::string& str) {
    int len = static_cast<int>(str.size());
    writePrimitive(file, len);
    file.write(str.data(), len);
}

void SerializationUtils::readString(std::ifstream& file, std::string& str) {
    int len = 0;
    readPrimitive(file, len);
    str.resize(len);
    if (len > 0)
        file.read(&str[0], len);
}

// Vector
template<typename T>
void SerializationUtils::writeVector(std::ofstream& file, const std::vector<T>& vec) {
    int len = static_cast<int>(vec.size());
    writePrimitive(file, len);
    for (const T& item : vec)
        writePrimitive(file, item);
}

template<typename T>
void SerializationUtils::readVector(std::ifstream& file, std::vector<T>& vec) {
    int len = 0;
    readPrimitive(file, len);
    vec.resize(len);
    for (int i = 0; i < len; ++i)
        readPrimitive(file, vec[i]);
}

// Specialized for vector<string>
void SerializationUtils::writeStringVector(std::ofstream& file, const std::vector<std::string>& vec) {
    int len = static_cast<int>(vec.size());
    writePrimitive(file, len);
    for (const std::string& s : vec)
        writeString(file, s);
}
void SerializationUtils::readStringVector(std::ifstream& file, std::vector<std::string>& vec) {
    int len = 0;
    readPrimitive(file, len);
    vec.resize(len);
    for (int i = 0; i < len; ++i)
        readString(file, vec[i]);
}

// Explicit template instantiation (needed if using .cpp for templates)
// template void SerializationUtils::writePrimitive<int>(std::ofstream&, const int&);
// template void SerializationUtils::readPrimitive<int>(std::ifstream&, int&);
// template void SerializationUtils::writePrimitive<double>(std::ofstream&, const double&);
// template void SerializationUtils::readPrimitive<double>(std::ifstream&, double&);
// template void SerializationUtils::writePrimitive<bool>(std::ofstream&, const bool&);
// template void SerializationUtils::readPrimitive<bool>(std::ifstream&, bool&);
// ... Add more as needed
// Explicit template instantiations (add at the end of the file)
template void SerializationUtils::writePrimitive<int>(std::ofstream&, const int&);
template void SerializationUtils::writePrimitive<double>(std::ofstream&, const double&);
template void SerializationUtils::writePrimitive<bool>(std::ofstream&, const bool&);
template void SerializationUtils::writePrimitive<char>(std::ofstream&, const char&);

template void SerializationUtils::readPrimitive<int>(std::ifstream&, int&);
template void SerializationUtils::readPrimitive<double>(std::ifstream&, double&);
template void SerializationUtils::readPrimitive<bool>(std::ifstream&, bool&);
template void SerializationUtils::readPrimitive<char>(std::ifstream&, char&);

template void SerializationUtils::writeVector<int>(std::ofstream&, const std::vector<int>&);
template void SerializationUtils::readVector<int>(std::ifstream&, std::vector<int>&);

