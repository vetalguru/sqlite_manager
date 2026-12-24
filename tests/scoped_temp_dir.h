#ifndef SQLITE_MANAGER_TESTS_SCOPED_TEMP_DIR_H
#define SQLITE_MANAGER_TESTS_SCOPED_TEMP_DIR_H

#include <gtest/gtest.h>
#include <stdlib.h>  // mkdtemp (POSIX)

#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>

namespace sqlite_manager_test {

// A fresh, uniquely named directory for one test's files, removed with
// everything in it on destruction - also when an assertion ends the test
// early. ctest runs every test in its own process, so tests that shared a
// fixed file name overwrote each other's database under `ctest -j`.
class ScopedTempDir {
public:
    ScopedTempDir() : path_(::testing::TempDir() + "sqlite_manager_XXXXXX") {
        if (mkdtemp(path_.data()) == nullptr) {
            throw std::runtime_error("cannot create a directory from " + path_);
        }
    }
    ~ScopedTempDir() {
        std::error_code ec;  // best effort: never throw from a destructor
        std::filesystem::remove_all(path_, ec);
    }

    ScopedTempDir(const ScopedTempDir&) = delete;
    ScopedTempDir& operator=(const ScopedTempDir&) = delete;
    ScopedTempDir(ScopedTempDir&&) = delete;
    ScopedTempDir& operator=(ScopedTempDir&&) = delete;

    // Path of the file `name` inside the directory; does not create it.
    std::string File(const std::string& name) const {
        return path_ + "/" + name;
    }

private:
    std::string path_;
};

}  // namespace sqlite_manager_test

#endif  // SQLITE_MANAGER_TESTS_SCOPED_TEMP_DIR_H
