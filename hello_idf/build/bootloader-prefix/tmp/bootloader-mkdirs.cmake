# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Espressif/frameworks/esp-idf-v4.4.7/components/bootloader/subproject"
  "D:/google drive/Coding/esp32-ex1/hello_idf/build/bootloader"
  "D:/google drive/Coding/esp32-ex1/hello_idf/build/bootloader-prefix"
  "D:/google drive/Coding/esp32-ex1/hello_idf/build/bootloader-prefix/tmp"
  "D:/google drive/Coding/esp32-ex1/hello_idf/build/bootloader-prefix/src/bootloader-stamp"
  "D:/google drive/Coding/esp32-ex1/hello_idf/build/bootloader-prefix/src"
  "D:/google drive/Coding/esp32-ex1/hello_idf/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/google drive/Coding/esp32-ex1/hello_idf/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
