#pragma once

#include <filesystem>
#include <opencv2/opencv.hpp>

class PhotoAnalyzer 
{
public:
  bool load(const std::filesystem::path& path);

  int width() const;
  int height() const;
  int channels() const;

  bool toGray();

  double sharpness() const;

private:
  cv::Mat image_;
  cv::Mat gray_;
  
};