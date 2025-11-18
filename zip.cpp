#include "zip.hpp"
#include <cassert>
#include <cstdint>
#include <ctime>
#include <print>

#include "minizip-ng/mz.h"
#include "minizip-ng/mz_os.h"
#include "minizip-ng/mz_strm.h"
#include "minizip-ng/mz_strm_os.h"
#include "minizip-ng/mz_zip.h"
#include "minizip-ng/mz_zip_rw.h"

PackageZipper::PackageZipper(const std::string &filename) {
  m_stream = mz_stream_os_create();
  assert(m_stream != nullptr);

  m_zip = mz_zip_writer_create();
  assert(m_zip != nullptr);

  int res = mz_stream_os_open(m_stream, filename.c_str(), MZ_OPEN_MODE_CREATE);
  if(res != MZ_OK)
    std::println("Failed to open file for writing! E{}", res);
  assert(res == MZ_OK);

  res = mz_zip_writer_open(m_zip, m_stream, 0);
  if(res != MZ_OK)
    std::println("Failed to open zip for writing! E{}", res);
  assert(res == MZ_OK);
}

PackageZipper::PackageZipper(PackageZipper &&other) {
  m_stream = other.m_stream;
  other.m_stream = nullptr;

  m_zip = other.m_zip;
  other.m_zip = nullptr;
}

PackageZipper::~PackageZipper() {
  if (m_zip != nullptr)
    mz_zip_writer_close(m_zip);
  m_zip = nullptr;

  if (m_stream != nullptr)
    mz_stream_os_close(m_stream);
  m_stream = nullptr;
}

bool PackageZipper::writeEntry(const std::string& name, const void* content, std::size_t size, bool compress) {
  mz_zip_file fileInfo = {0};
  fileInfo.filename = name.c_str();
  fileInfo.modified_date = std::time(nullptr);
  fileInfo.version_madeby = MZ_VERSION_MADEBY;
  fileInfo.compression_method = compress ? MZ_COMPRESS_METHOD_DEFLATE : MZ_COMPRESS_METHOD_STORE;
  fileInfo.flag = MZ_ZIP_FLAG_UTF8;
  fileInfo.external_fa = 010644 << 16;

  int res = mz_zip_writer_entry_open(m_zip, &fileInfo);
  if (res != MZ_OK) {
    std::println("Failed to open zip entry '{}' for writing! E{}", name, res);
    return false;
  }

  mz_zip_writer_entry_write(m_zip, content, static_cast<int32_t>(size));

  res = mz_zip_writer_entry_close(m_zip);
  if (res != MZ_OK) {
    std::println("Failed to close zip entry '{}''! E{}", name, res);
    return false;
  }

  return true;
}
