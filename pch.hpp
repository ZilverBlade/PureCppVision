#pragma once

#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
#include <unordered_set>
#include <set>
#include <string>
#include <stdexcept>
#include <chrono>
#include <format>
#include <regex>
#include <filesystem>
#include <stacktrace>

#include <opencv2/opencv.hpp>
#include <opencv2/core/utils/logger.hpp>
#include <NumCpp.hpp>
#include <NumCpp/Functions/histogram.hpp>
#include <matplot/matplot.h>


extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char*);

static void print_(const std::string& str) {
    OutputDebugStringA((str + "\n").c_str());
}
#define print(...) print_(std::format(__VA_ARGS__))

static nc::NdArray<uchar> np_array(const cv::Mat& img) {
    nc::NdArray<uchar> numcpp_array(img.data, img.rows, img.cols);
    return numcpp_array;
}
using str = std::string;
template <typename K, typename V>
using dict = std::map<K, V>;
template <typename T>
using list = std::vector<T>;

#define global static
#define let auto
#define ref auto&
#define const const auto&
#define lambda [&]
#define returns ->
#define def auto
#define for for(
#define foreach for const
#define in :

using namespace std::chrono_literals;
namespace fs = std::filesystem;
    namespace np = nc;
    namespace plt = matplot;
    namespace cv2 = cv;
    using error = std::runtime_error;
    template <typename T, typename U>
using pair = std::pair<T, U>;
#define fmt std::format
template<typename T>
struct ___pattern_counter {
    T v;
    bool c;
};


#define if if(
#define then )
#define pattern(x) for ___pattern_counter ____x = {x,false}; ____x.c; ____x.c=false then
#define match(y) if (y) == (____x.v) then
#define otherwise else
#define path_ (fs::path)
#define regx_ (std::regex)

#define append push_back
