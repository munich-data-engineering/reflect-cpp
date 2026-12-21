# A separate project that the reflectcpp-find-package test configures against
# an installed reflect-cpp.
cmake_minimum_required(VERSION 3.23)

project(reflectcpp-find-package LANGUAGES NONE)

# Only the version lookup is checked. The package is not REQUIRED, because the
# libraries used by the enabled formats may not be findable from this project.
find_package(reflectcpp ${EXPECTED_VERSION} CONFIG QUIET)

if (NOT "${reflectcpp_VERSION}" VERSION_EQUAL "${EXPECTED_VERSION}")
    message(FATAL_ERROR
        "find_package(reflectcpp ${EXPECTED_VERSION}) found version \"${reflectcpp_VERSION}\".\n"
        "Considered: ${reflectcpp_CONSIDERED_CONFIGS} (${reflectcpp_CONSIDERED_VERSIONS})"
    )
endif ()
