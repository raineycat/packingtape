#pragma once

#include <string>

class PackageZipper {
  public:
    PackageZipper(const std::string& filename);
    PackageZipper(const PackageZipper&) = delete;
    PackageZipper(PackageZipper&&);
    ~PackageZipper();

    bool writeEntry(const std::string& name, const void* content, std::size_t length, bool compress);

    private:
      void* m_stream = nullptr;
      void* m_zip = nullptr;
};
