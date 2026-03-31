#include <Windows.h>
#include "pch.hpp"
#include "App.hpp"
#undef const
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_WARNING);
    try {
        App::Run();
        cv::waitKey(0);
    }
    catch (const cv::Exception& ex) {
        std::string errorMsg = "OpenCV Error: " + ex.err +
            "\n\nFunction: " + ex.func +
            "\nFile: " + ex.file +
            "\nLine: " + std::to_string(ex.line);

        MessageBoxA(NULL, errorMsg.c_str(), "OpenCV Exception Thrown", MB_ICONERROR | MB_OK);
        return EXIT_FAILURE;
    }
    catch (const std::exception& ex) {
        auto trace = std::stacktrace::current();
        MessageBoxA(NULL, std::format("{}\nat\n{}", ex.what(), trace).c_str(), "Standard Exception Thrown", MB_ICONERROR | MB_OK);
        return EXIT_FAILURE;
    }
    catch (...) {
        auto trace = std::stacktrace::current();
        MessageBoxA(NULL, std::format("{}\nat\n{}", "An unknown error occurred.", trace).c_str(), "Unknown Exception", MB_ICONERROR | MB_OK);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}